/*
 * This file is part of romHEX14.
 * Copyright (C) 2026 Cristian Tabuyo <contact@romhex14.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "romcompare.h"
#include "mapvaluecodec.h"
#include <cmath>
#include <cstring>
#include <limits>
#include <utility>

QVector<ByteDiff> RomCompare::diffBytes(const QByteArray &ref, const QByteArray &cmp)
{
    QVector<ByteDiff> diffs;
    int len = qMin(ref.size(), cmp.size());
    for (int i = 0; i < len; ++i) {
        uint8_t rb = (uint8_t)ref[i];
        uint8_t cb = (uint8_t)cmp[i];
        if (rb != cb)
            diffs.append({(uint32_t)i, rb, cb});
    }
    return diffs;
}

ByteDiffSummary RomCompare::diffBytesSummary(const QByteArray &ref, const QByteArray &cmp)
{
    ByteDiffSummary s;
    const qint64 len = qMin(ref.size(), cmp.size());
    if (len <= 0) return s;

    const char *r = ref.constData();
    const char *c = cmp.constData();

    // Word-stride scan: process 8 bytes at a time using memcmp-style XOR for
    // cache-friendly throughput, then narrow into the differing word to find
    // the first offset and tally byte-level diffs without per-byte branches.
    qint64 i = 0;
    const qint64 wordEnd = len & ~qint64(7);
    for (; i < wordEnd; i += 8) {
        quint64 a, b;
        std::memcpy(&a, r + i, 8);
        std::memcpy(&b, c + i, 8);
        if (a == b) continue;
        // Find which bytes within the word differ.
        for (int k = 0; k < 8; ++k) {
            if (((quint8 *)&a)[k] != ((quint8 *)&b)[k]) {
                if (s.firstOffset < 0) s.firstOffset = i + k;
                ++s.count;
            }
        }
    }
    // Tail bytes (< 8)
    for (; i < len; ++i) {
        if ((quint8)r[i] != (quint8)c[i]) {
            if (s.firstOffset < 0) s.firstOffset = i;
            ++s.count;
        }
    }
    return s;
}

QVector<DiffRun> RomCompare::diffRuns(const QByteArray &ref, const QByteArray &cmp)
{
    QVector<DiffRun> runs;
    const qint64 len = qMin(ref.size(), cmp.size());
    if (len <= 0) return runs;

    const char *r = ref.constData();
    const char *c = cmp.constData();

    qint64 runStart = -1;   // -1 = not in a run
    auto closeRun = [&](qint64 endExclusive) {
        if (runStart >= 0) {
            runs.append({ runStart, endExclusive - runStart });
            runStart = -1;
        }
    };

    qint64 i = 0;
    const qint64 wordEnd = len & ~qint64(7);
    for (; i < wordEnd; i += 8) {
        quint64 a, b;
        std::memcpy(&a, r + i, 8);
        std::memcpy(&b, c + i, 8);
        if (a == b) {
            closeRun(i);
            continue;
        }
        for (int k = 0; k < 8; ++k) {
            const bool diff = ((quint8 *)&a)[k] != ((quint8 *)&b)[k];
            if (diff) {
                if (runStart < 0) runStart = i + k;
            } else {
                closeRun(i + k);
            }
        }
    }
    for (; i < len; ++i) {
        if ((quint8)r[i] != (quint8)c[i]) {
            if (runStart < 0) runStart = i;
        } else {
            closeRun(i);
        }
    }
    closeRun(len);
    return runs;
}

QVector<DiffCluster> RomCompare::diffClusters(const QByteArray &ref, const QByteArray &cmp)
{
    // Group nearby differences in a calibration table without dropping singletons.
    constexpr int kClusterGap = 16;
    QVector<DiffCluster> clusters;
    const int length = qMin(ref.size(), cmp.size());
    int lastDiff = -1;
    for (int i = 0; i < length; ++i) {
        if (ref.at(i) == cmp.at(i)) continue;
        if (lastDiff < 0 || i - lastDiff > kClusterGap) {
            clusters.append({i, 1, 1});
        } else {
            auto &cluster = clusters.last();
            cluster.length = i - cluster.start + 1;
            ++cluster.diffBytes;
        }
        lastDiff = i;
    }
    return clusters;
}

namespace {
double physicalDelta(const CodecResult &reference, const CodecResult &comparison,
                     const MapInfo &map, int cellWidth)
{
    if (!reference.isUsable() || !comparison.isUsable())
        return std::numeric_limits<double>::quiet_NaN();

    if (MapValueCodec::isFloatingPoint(map)
        || (map.hasScaling && map.scaling.type == CompuMethod::Type::RationalFunction)) {
        return comparison.physicalValue - reference.physicalValue;
    }

    // Subtract in storage precision before converting to double. This keeps
    // adjacent 64-bit integers distinct and avoids cancelling a scaling offset.
    const quint64 signBit = map.dataSigned ? (quint64{1} << (cellWidth * 8 - 1)) : 0;
    const quint64 refOrdered = reference.rawBits ^ signBit;
    const quint64 cmpOrdered = comparison.rawBits ^ signBit;
    const double rawDelta = cmpOrdered >= refOrdered ? double(cmpOrdered - refOrdered)
                                                      : -double(refOrdered - cmpOrdered);
    return map.hasScaling && map.scaling.type == CompuMethod::Type::Linear
        ? rawDelta * map.scaling.linA : rawDelta;
}
} // namespace

QVector<MapDiff> RomCompare::diffMaps(const QByteArray &refRom,
                                      const QByteArray &cmpRom,
                                      const QVector<MapInfo> &maps,
                                      ByteOrder byteOrder,
                                      const QMap<QString, uint32_t> &cmpOffsets)
{
    QVector<MapDiff> diffs;

    for (const MapInfo &m : maps) {
        const uint32_t cmpOff = cmpOffsets.value(m.name, m.address);
        const qint64 cellCount = qint64(m.dimensions.x) * qMax(1, m.dimensions.y);
        if (cellCount <= 0 || cellCount > std::numeric_limits<int>::max()) continue;
        const int cellSize = MapValueCodec::cellWidth(m);
        const quint64 dataLen = quint64(cellCount) * cellSize;
        const quint64 refStart = quint64(m.address) + m.mapDataOffset;
        const quint64 cmpStart = quint64(cmpOff) + m.mapDataOffset;
        constexpr quint64 addressLimit = quint64{1} << 32;
        if (refStart + dataLen > qMin(addressLimit, quint64(refRom.size()))
            || cmpStart + dataLen > qMin(addressLimit, quint64(cmpRom.size()))) {
            continue;
        }
        const char *refBytes = refRom.constData() + qsizetype(refStart);
        const char *cmpBytes = cmpRom.constData() + qsizetype(cmpStart);
        if (std::memcmp(refBytes, cmpBytes, size_t(dataLen)) == 0) continue;

        MapDiff md;
        md.map       = m;
        md.map.dimensions.y = qMax(1, m.dimensions.y);
        md.map.dataSize = cellSize;
        md.refOffset = m.address;
        md.cmpOffset = cmpOff;
        md.cellDeltas.resize(cellCount);

        int comparableCells = 0;
        for (int cell = 0; cell < cellCount; ++cell) {
            const quint64 relative = quint64(cell) * cellSize;
            double delta = 0.0;
            if (std::memcmp(refBytes + relative, cmpBytes + relative, cellSize) != 0) {
                ++md.changedCells;
                const auto reference = MapValueCodec::decode(refRom, uint32_t(refStart + relative), m, byteOrder);
                const auto comparison = MapValueCodec::decode(cmpRom, uint32_t(cmpStart + relative), m, byteOrder);
                delta = physicalDelta(reference, comparison, m, cellSize);
            }
            md.cellDeltas[cell] = delta;
            if (std::isfinite(delta)) {
                const double magnitude = std::fabs(delta);
                md.maxAbsDelta = qMax(md.maxAbsDelta, magnitude);
                md.avgAbsDelta += (magnitude - md.avgAbsDelta) / ++comparableCells;
            } else {
                ++md.unavailableChanges;
            }
        }

        diffs.append(std::move(md));
    }

    return diffs;
}
