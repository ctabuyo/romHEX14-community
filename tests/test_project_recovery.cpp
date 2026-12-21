/*
 * This file is part of romHEX14.
 * Copyright (C) 2026 Cristian Tabuyo <contact@romhex14.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "project.h"
#include "projectregistry.h"
#include "romparser.h"
#include <QBuffer>
#include <QCoreApplication>
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <QUuid>
#include <memory>

#define CHECK(expr) do { if (!(expr)) { qCritical() << __LINE__ << #expr; return 1; } } while (false)

class ShortWriter : public QBuffer {
    qint64 writeData(const char *data, qint64 size) override
    {
        return QBuffer::writeData(data, size - 1);
    }
};

int main(int argc, char **argv)
{
    QCoreApplication app(argc, argv);
    QStandardPaths::setTestModeEnabled(true);
    app.setApplicationName(QUuid::createUuid().toString(QUuid::WithoutBraces));
    QTemporaryDir dir;
    CHECK(dir.isValid());

    CHECK(!parseROMData({}).ok);
    CHECK(!parseROMData(":00000001FF\n").ok);
    const QByteArray data(64, '\x21');
    const auto parsed = parseROMData(writeIntelHex(data, 0x8100));
    CHECK(parsed.ok && parsed.baseAddress == 0x8100 && parsed.data == data);

    Project project;
    project.name = QStringLiteral("Example");
    project.currentData = data;
    MapInfo map;
    map.name = QStringLiteral("Load");
    map.mapDataOffset = 2;
    map.dimensions.x = 2;
    map.dimensions.y = 1;
    map.dataSize = 2;
    project.maps.append(map);
    LinkedRom link;
    link.data = data;
    link.targetBaseAddress = parsed.baseAddress;
    link.axisOffsets.insert(10, 22);
    link.mapOffsets.insert(map.name, 58);
    link.mapConfidence.insert(map.name, 40);
    CHECK(link.adoptedOffsets(project.maps).isEmpty());
    link.mapConfidence[map.name] = 95;
    CHECK(link.adoptedOffsets({map, map}).isEmpty());
    CHECK(link.adoptedOffsets(project.maps) == link.mapOffsets);
    link.mapOffsets[map.name] = 59;
    CHECK(link.adoptedOffsets(project.maps).isEmpty());
    link.mapOffsets[map.name] = 58;
    project.linkedRoms.append(link);

    QString error;
    const QString path = dir.filePath("first.rx14proj");
    CHECK(project.saveAs(path, &error));
    project.modified = true;
    project.currentData[0] = '\x33';
    CHECK(!project.saveAs(dir.filePath("missing/sub.rx14proj"), &error));
    CHECK(!error.isEmpty() && project.modified && project.filePath == path);
    QFile source(dir.filePath("source.bin"));
    CHECK(source.open(QIODevice::WriteOnly) && source.write(data) == data.size());
    source.close();
    project.romPath = source.fileName();
    CHECK(!project.saveAs(source.fileName(), &error) && project.filePath == path);
    CHECK(source.open(QIODevice::ReadOnly) && source.readAll() == data);

    ShortWriter shortWriter;
    CHECK(shortWriter.open(QIODevice::WriteOnly));
    CHECK(!project.saveToStream(&shortWriter, &error));

    auto &registry = ProjectRegistry::instance();
    registry.registerProject(path, &project);
    CHECK(registry.renameProject(path, "Custom name"));
    const QString moved = dir.filePath("moved.rx14proj");
    CHECK(QFile::rename(path, moved));
    std::unique_ptr<Project> loaded(Project::open(moved, nullptr, &error, false));
    CHECK(loaded && loaded->currentData == data && loaded->linkedRoms.size() == 1);
    const auto &restored = loaded->linkedRoms.first();
    CHECK(restored.axisOffsets == link.axisOffsets && restored.targetBaseAddress == link.targetBaseAddress);
    CHECK(restored.adoptedOffsets(loaded->maps) == link.mapOffsets);
    registry.registerProject(moved, loaded.get());
    CHECK(registry.relocateProject(path, moved, loaded.get()));
    CHECK(registry.entries().size() == 1 && registry.entries().first().path == moved);
    CHECK(registry.entries().first().name == "Custom name");

    QFile invalid(dir.filePath("truncated.rx14proj"));
    CHECK(invalid.open(QIODevice::WriteOnly) && invalid.write("41XR") == 4);
    invalid.close();
    CHECK(!Project::open(invalid.fileName(), nullptr, &error, false) && !error.isEmpty());

    // Validating a new location must not migrate or overwrite the selected file.
    QFile legacy(dir.filePath("old.rx14proj"));
    const QByteArray json = R"({"name":"Sample","currentData":"AQI="})";
    CHECK(legacy.open(QIODevice::WriteOnly) && legacy.write(json) == json.size());
    legacy.close();
    loaded.reset(Project::open(legacy.fileName(), nullptr, &error, false));
    CHECK(loaded && legacy.open(QIODevice::ReadOnly) && legacy.readAll() == json);
    CHECK(!QFile::exists(legacy.fileName() + ".legacy.bak"));

    QDir testDir(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation));
    testDir.remove("registry.json");
    testDir.rmdir(testDir.absolutePath());
    return 0;
}
