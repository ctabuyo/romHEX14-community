/*
 * This file is part of romHEX14.
 * Copyright (C) 2026 Cristian Tabuyo <contact@romhex14.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "TuneReport.h"
#include "mapvaluecodec.h"

#include <QCoreApplication>
#include <QLocale>
#include <algorithm>
#include <cmath>
#include <limits>

namespace tunereport {

namespace {

QPair<qsizetype, qsizetype> cellRange(const MapInfo &map, qsizetype imageSize)
{
    const quint64 start = quint64(map.address) + map.mapDataOffset;
    if (start >= quint64(imageSize) || start > std::numeric_limits<uint32_t>::max())
        return {};
    const int width = MapValueCodec::cellWidth(map);
    const quint64 cells = quint64(qMax(1, map.dimensions.x)) * qMax(1, map.dimensions.y);
    const quint64 available = (quint64(imageSize) - start) / width;
    return {qsizetype(start), qsizetype(start + qMin(cells, available) * width)};
}

QString fmt(double v)
{
    if (!std::isfinite(v)) return QStringLiteral("—");
    // Compact but readable: integers stay integer, else up to 3 decimals.
    if (std::abs(v) < 1e15 && std::abs(v - std::llround(v)) < 1e-9)
        return QString::number(static_cast<long long>(std::llround(v)));
    return std::abs(v) >= 1e15 ? QLocale::c().toString(v, 'g', 8)
                               : QLocale::c().toString(v, 'f', 3);
}

QString translated(const char *source)
{
    return QCoreApplication::translate("TuneReport", source);
}

} // namespace

QVector<MapChange> analyze(const QVector<MapInfo> &maps,
                           const QByteArray &stock,
                           const QByteArray &tuned,
                           ByteOrder projectByteOrder)
{
    QVector<MapChange> out;
    out.reserve(maps.size());

    for (const auto &m : maps) {
        const int ds = MapValueCodec::cellWidth(m);
        const int cols = qMax(1, m.dimensions.x);
        const int rows = qMax(1, m.dimensions.y);
        const auto [start, end] = cellRange(m, qMin(stock.size(), tuned.size()));
        if (start == end) continue;

        MapChange c;
        c.name       = m.name;
        c.folderPath = m.folderPath;
        c.type       = m.type;
        c.unit       = m.hasScaling ? m.scaling.unit : QString();
        c.address    = m.address;
        c.cols       = cols;
        c.rows       = rows;
        c.totalCells = (end - start) / ds;

        double sMin =  std::numeric_limits<double>::infinity();
        double sMax = -std::numeric_limits<double>::infinity();
        double tMin =  std::numeric_limits<double>::infinity();
        double tMax = -std::numeric_limits<double>::infinity();
        double stockMean = 0, tunedMean = 0;
        int counted = 0, changed = 0;

        for (qsizetype pos = start; pos < end; pos += ds) {
            const auto before = MapValueCodec::decode(stock, uint32_t(pos), m, projectByteOrder);
            const auto after = MapValueCodec::decode(tuned, uint32_t(pos), m, projectByteOrder);
            if (before.rawBytes != after.rawBytes) changed++;
            if (!before.isUsable() || !after.isUsable()) continue;
            const double ps = before.physicalValue;
            const double pt = after.physicalValue;
            sMin = qMin(sMin, ps); sMax = qMax(sMax, ps);
            tMin = qMin(tMin, pt); tMax = qMax(tMax, pt);
            const double weight = 1.0 / ++counted;
            stockMean = stockMean * (1.0 - weight) + ps * weight;
            tunedMean = tunedMean * (1.0 - weight) + pt * weight;
        }

        c.changedCells = changed;
        c.changed      = changed > 0;
        c.decodedCells = counted;
        if (counted) {
            c.stockMin = sMin; c.stockMax = sMax; c.stockMean = stockMean;
            c.tunedMin = tMin; c.tunedMax = tMax; c.tunedMean = tunedMean;
        }
        out.append(c);
    }
    return out;
}

ByteChanges analyzeBytes(const QVector<MapInfo> &maps,
                         const QByteArray &stock, const QByteArray &tuned)
{
    QVector<QPair<qsizetype, qsizetype>> covered;
    const qsizetype comparableSize = qMin(stock.size(), tuned.size());
    for (const auto &map : maps) {
        const auto range = cellRange(map, comparableSize);
        if (range.first != range.second) covered.append(range);
    }
    std::sort(covered.begin(), covered.end());

    ByteChanges result;
    qsizetype coveredUntil = 0;
    qsizetype previousOutside = -2;
    auto nextCoverage = covered.begin();
    const qsizetype size = qMax(stock.size(), tuned.size());
    for (qsizetype offset = 0; offset < size; ++offset) {
        if (offset < comparableSize && stock.at(offset) == tuned.at(offset)) continue;
        ++result.changed;
        while (nextCoverage != covered.end() && nextCoverage->first <= offset) {
            coveredUntil = qMax(coveredUntil, nextCoverage->second);
            ++nextCoverage;
        }
        if (offset < coveredUntil) continue;
        ++result.outsideMapCells;
        if (offset != previousOutside + 1) {
            ++result.outsideRangeCount;
            if (result.outsideRangeCount <= 12)
                result.outsideRanges.append({offset, offset});
        } else if (result.outsideRangeCount <= 12) {
            result.outsideRanges.last().second = offset;
        }
        previousOutside = offset;
    }
    return result;
}

QString renderHtml(const QVector<MapChange> &changes, const ByteChanges &bytes, const Options &opt)
{
    qsizetype changedMaps = 0;
    qint64 changedCells = 0;
    QString rows;
    for (const auto &change : changes) {
        if (change.changed) {
            ++changedMaps;
            changedCells += change.changedCells;
        } else if (!opt.includeUnchanged) {
            continue;
        }

        const QString unit = change.unit.isEmpty() ? QString()
            : QStringLiteral(" ") + change.unit.toHtmlEscaped();
        const QString dims = change.rows > 1 ? QStringLiteral("%1×%2").arg(change.cols).arg(change.rows)
            : QString::number(change.cols);
        const QString folder = change.folderPath.isEmpty() ? QString()
            : QStringLiteral("<span class=\"folder\">%1 / </span>").arg(change.folderPath.toHtmlEscaped());
        const auto range = [&](double min, double max) {
            return change.decodedCells ? QStringLiteral("%1 / %2").arg(fmt(min) + unit, fmt(max) + unit)
                : QStringLiteral("—");
        };
        const double delta = change.tunedMean - change.stockMean;
        const bool showDelta = change.decodedCells && std::isfinite(delta);
        const auto deltaClass = showDelta ? (delta > 0 ? QStringLiteral("up") : delta < 0
            ? QStringLiteral("dn") : QString()) : QString();
        const QString deltaValue = showDelta ? (delta >= 0 ? QStringLiteral("+") : QString()) + fmt(delta) + unit
            : QStringLiteral("—");
        rows += QStringLiteral(
            "<tr class=\"%1\"><th scope=\"row\" class=\"mapname\">%2%3</th>"
            "<td>%4</td><td class=\"mono\">0x%5</td><td class=\"num\">%6</td>"
            "<td class=\"num\">%7</td><td class=\"num\">%8</td><td class=\"num %9\">%10</td>"
            "<td class=\"num\">%11</td><td class=\"num\">%12</td></tr>\n")
            .arg(change.changed ? QStringLiteral("chg") : QString(),
                 folder, change.name.toHtmlEscaped(), change.type.toHtmlEscaped(),
                 QString::number(change.address, 16), dims,
                 range(change.stockMin, change.stockMax), range(change.tunedMin, change.tunedMax),
                 deltaClass, deltaValue,
                 QStringLiteral("%1/%2").arg(change.changedCells).arg(change.totalCells),
                 QStringLiteral("%1/%2").arg(change.decodedCells).arg(change.totalCells));
    }

    QString head;
    const auto addMetadata = [&](const char *label, const QString &value) {
        if (!value.isEmpty())
            head += QStringLiteral("<div><dt>%1</dt><dd>%2</dd></div>")
                .arg(translated(label).toHtmlEscaped(), value.toHtmlEscaped());
    };
    addMetadata("Project", opt.projectName);
    addMetadata("Vehicle", opt.vehicle);
    addMetadata("ECU", opt.ecuName);
    addMetadata("Project software ID", opt.softwareVersion);
    addMetadata("Project hardware ID", opt.hardwareNumber);
    addMetadata("Target calibration ID (entered by operator)", opt.calibrationId);
    addMetadata("Author", opt.author);
    addMetadata("Generated", opt.generatedAt);
    addMetadata("Baseline SHA-256", opt.stockSha256);
    addMetadata("Output SHA-256", opt.tunedSha256);
    if (!opt.tunedSha256.isEmpty()) addMetadata("Output size (bytes)", QLocale().toString(opt.tunedSize));
    addMetadata("Rollback source", opt.rollbackSource);

    QStringList outsideRanges;
    for (const auto &[first, last] : bytes.outsideRanges) {
        const QString from = QStringLiteral("0x%1").arg(first, 0, 16);
        outsideRanges.append(first == last ? from
            : QStringLiteral("%1–0x%2").arg(from).arg(last, 0, 16));
    }
    const QString byteNote = translated(
        "%1 bytes differ from the baseline. %2 bytes in %3 ranges are outside known map cells.")
        .arg(bytes.changed).arg(bytes.outsideMapCells).arg(bytes.outsideRangeCount);
    QString details = QStringLiteral("<section class=\"note\"><h2>%1</h2><p>%2</p>")
        .arg(translated("File comparison").toHtmlEscaped(), byteNote.toHtmlEscaped());
    if (!outsideRanges.isEmpty()) {
        details += QStringLiteral("<p class=\"mono\">%1%2</p><p>%3</p>")
            .arg(outsideRanges.join(QStringLiteral(", ")),
                 bytes.outsideRangeCount > outsideRanges.size() ? QStringLiteral(", …") : QString(),
                 translated("These offsets can include axes, headers, checksum areas, or undefined data.").toHtmlEscaped());
    }
    if (!opt.checksumNote.isEmpty()) {
        details += QStringLiteral("<h2>%1</h2><p class=\"multiline\">%2</p>")
            .arg(translated("Checksum").toHtmlEscaped(), opt.checksumNote.toHtmlEscaped());
    }
    details += QStringLiteral("<h2>%1</h2>").arg(translated("Log evidence").toHtmlEscaped());
    if (opt.logEvidence.isEmpty()) {
        details += QStringLiteral("<p>%1</p>").arg(translated("No evidence is linked to this ROM.").toHtmlEscaped());
    } else {
        details += QStringLiteral("<ul>");
        for (const auto &evidence : opt.logEvidence)
            details += QStringLiteral("<li>%1</li>").arg(evidence.toHtmlEscaped());
        details += QStringLiteral("</ul>");
    }
    details += QStringLiteral("</section>");

    QString mapTable;
    if (rows.isEmpty()) {
        mapTable = QStringLiteral("<p>%1</p>").arg(translated("No mapped cell differences to display.").toHtmlEscaped());
    } else {
        mapTable = QStringLiteral(
            "<div class=\"table-wrap\"><table><thead><tr>"
            "<th scope=\"col\">%1</th><th scope=\"col\">%2</th><th scope=\"col\">%3</th><th scope=\"col\">%4</th>"
            "<th scope=\"col\">%5</th><th scope=\"col\">%6</th><th scope=\"col\">%7</th><th scope=\"col\">%8</th>"
            "<th scope=\"col\">%9</th></tr></thead><tbody>%10</tbody></table></div><p class=\"sub\">%11</p>")
            .arg(translated("Map").toHtmlEscaped(), translated("Type").toHtmlEscaped(),
                 translated("Address").toHtmlEscaped(), translated("Dimensions").toHtmlEscaped(),
                 translated("%1 (min/max)").arg(opt.stockLabel).toHtmlEscaped(),
                 translated("%1 (min/max)").arg(opt.tunedLabel).toHtmlEscaped(),
                 translated("Mean difference").toHtmlEscaped(), translated("Changed cells").toHtmlEscaped(),
                 translated("Decoded pairs").toHtmlEscaped(), rows,
                 translated("Ranges and means use cells that could be decoded in both files. Changed cells count byte differences.").toHtmlEscaped());
    }
    const QString title = opt.projectName.isEmpty() ? translated("Tuning Report")
        : translated("%1 — Tuning Report").arg(opt.projectName);
    const QString summary = translated("%1 of %2 maps changed, with %3 modified cells.")
        .arg(changedMaps).arg(changes.size()).arg(changedCells);

    return QStringLiteral(R"HTML(<!doctype html>
<html lang="%1"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1">
<title>%2</title>
<style>
 body{font:14px/1.55 -apple-system,Segoe UI,Roboto,sans-serif;color:#17212a;margin:32px auto;max-width:1120px;padding:0 22px;}
 h1{font-size:25px;margin:0 0 4px;} h2{font-size:15px;margin:12px 0 4px;} p{margin:0 0 9px;} .sub{color:#52606d;margin:0 0 18px;}
 dl.meta{display:grid;grid-template-columns:repeat(auto-fit,minmax(220px,1fr));gap:8px 24px;margin:0 0 18px;padding:12px 16px;
   background:#f6f7f9;border:1px solid #e3e6ea;border-radius:8px;}
 dl.meta dt{font-weight:600;color:#475461;} dl.meta dd{margin:0;overflow-wrap:anywhere;}
 .table-wrap{overflow-x:auto;margin-bottom:10px;} table{border-collapse:collapse;width:100%;font-size:13px;}
 th,td{border-bottom:1px solid #ececec;padding:6px 8px;text-align:left;vertical-align:top;}
 thead th{background:#f6f7f9;font-weight:600;border-bottom:2px solid #e3e6ea;}
 td.num{text-align:right;white-space:nowrap;} .mono{font-family:ui-monospace,Consolas,monospace;}
 .mapname{font-weight:600;} .folder{color:#52606d;font-weight:400;}
 tr.chg{background:#fffdf5;} .up{color:#0a7d29;} .dn{color:#b32020;}
 .note{margin:18px 0;padding:10px 14px;background:#eef6ff;border:1px solid #cfe3fb;border-radius:8px;}
 p.multiline{white-space:pre-line;} .note li,p{overflow-wrap:anywhere;}
 footer{margin-top:24px;color:#596775;font-size:12px;}
 @media print{body{margin:0;max-width:none;padding:0;} .table-wrap{overflow:visible;}}
</style></head><body>
<h1>%2</h1>
<p class="sub">%3</p>
<dl class="meta">%4</dl>
%5
<h2>%6</h2>
%7
<footer>%8</footer>
</body></html>
)HTML")
        .arg(translated("en").toHtmlEscaped(), title.toHtmlEscaped(), summary.toHtmlEscaped(), head, details,
             translated("Calibration maps").toHtmlEscaped(), mapTable, translated("Generated by romHEX14.").toHtmlEscaped());
}

} // namespace tunereport
