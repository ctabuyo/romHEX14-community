/*
 * This file is part of romHEX14.
 * Copyright (C) 2026 Cristian Tabuyo <contact@romhex14.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "mapvaluecodec.h"
#include "romcompare.h"

#include <QDebug>
#include <cmath>
#include <limits>

int main()
{
    int failures = 0;
    const auto check = [&](bool ok, const char *label) {
        if (!ok) {
            qCritical() << "FAIL:" << label;
            ++failures;
        }
    };

    // OLS cell order overrides the project, with inline axis data and a relocated target.
    constexpr auto order = ByteOrder::BigEndian;
    MapInfo map;
    map.name = QStringLiteral("table");
    map.cellDataType = 3;
    map.mapDataOffset = 1;
    const auto ref = QByteArray::fromHex("aa0001");
    const auto cmp = QByteArray::fromHex("1122bbff00");
    const auto linked = RomCompare::diffMaps(ref, cmp, {map}, order, {{map.name, 2}});
    check(linked.size() == 1 && linked[0].cellDeltas == QVector<double>{-1.0},
          "little-endian 256 to 255 is -1");

    map = {};
    map.dimensions = {2, 2};
    map.columnMajor = true;
    map.dataSize = 1;
    map.dataSigned = true;
    map.hasScaling = true;
    map.scaling.type = CompuMethod::Type::Linear;
    map.scaling.linA = 0.5;
    map.scaling.linB = 100;
    const auto scaled = RomCompare::diffMaps(QByteArray::fromHex("00ff0000"),
                                            QByteArray::fromHex("000100fc"), {map}, order);
    check(scaled.size() == 1 && scaled[0].changedCells == 2
          && scaled[0].cellDeltas == QVector<double>{0, 1, 0, -2}
          && scaled[0].maxAbsDelta == 2 && scaled[0].avgAbsDelta == 0.75,
          "signed linear deltas retain column-major storage order");

    map = {};
    map.dataSize = 4;
    map.cellDataType = 6;
    map.cellBigEndian = true;
    map.dimensions = {2, 1};
    const auto floating = RomCompare::diffMaps(QByteArray::fromHex("3f8000007fc00000"),
                                              QByteArray::fromHex("3fc0000040000000"), {map}, order);
    check(floating.size() == 1 && floating[0].changedCells == 2
          && floating[0].unavailableChanges == 1 && floating[0].cellDeltas[0] == 0.5
          && std::isnan(floating[0].cellDeltas[1]) && floating[0].avgAbsDelta == 0.5,
          "changed NaN remains visible without distorting numeric statistics");

    map = {};
    map.cellDataType = 11;
    const auto wide = RomCompare::diffMaps(QByteArray::fromHex("feffffffffffffff"),
                                          QByteArray::fromHex("ffffffffffffffff"), {map}, order);
    check(wide.size() == 1 && wide[0].cellDeltas == QVector<double>{1},
          "adjacent 64-bit integers stay distinct");
    check(RomCompare::diffMaps(ref, cmp, {map}, order).isEmpty(), "truncated map");
    map = {};
    map.address = std::numeric_limits<uint32_t>::max();
    map.mapDataOffset = 1;
    check(RomCompare::diffMaps(ref, cmp, {map}, order).isEmpty(), "address overflow");
    map = {};
    map.dimensions = {65536, 65536};
    check(RomCompare::diffMaps(ref, cmp, {map}, order).isEmpty(), "dimension overflow");

    AxisInfo axis;
    axis.hasPtsAddress = true;
    axis.ptsDataType = 3;
    axis.ptsSigned = true;
    axis.ptsAddress = 1;
    check(MapValueCodec::axisValue(ref, axis, 0, order) == 256
          && !MapValueCodec::axisValue(ref, axis, 1, order), "axis order and bounds");

    const QByteArray left(80, 0);
    auto right = left;
    for (int offset : {0, 24, 25, 29, 79}) right[offset] = 1;
    const auto clusters = RomCompare::diffClusters(left, right);
    check(clusters.size() == 3 && clusters[0].start == 0 && clusters[0].length == 1
          && clusters[1].start == 24 && clusters[1].length == 6 && clusters[1].diffBytes == 3
          && clusters[2].start == 79 && clusters[2].length == 1,
          "singletons before and after a denser cluster stay navigable in address order");
    check(RomCompare::diffClusters(left, left).isEmpty()
          && RomCompare::diffClusters({}, right).isEmpty(), "no differences or shared bytes");
    return failures ? 1 : 0;
}
