/*
 * This file is part of romHEX14.
 * Copyright (C) 2026 Cristian Tabuyo <contact@romhex14.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "savepoints/SavepointManager.h"

#include "project.h"
#include "util/Blake3.h"

#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSaveFile>
#include <QUuid>

SavepointManager::SavepointManager(QObject *parent)
    : QObject(parent) {}

Project *SavepointManager::project() const
{
    return m_project.data();
}

void SavepointManager::attachTo(Project *project)
{
    if (m_project == project) return;
    m_project = project;
    m_savepoints.clear();
    m_currentId.clear();

    if (m_project)
        load();
    emit savepointsChanged();
    emit currentChanged(m_currentId);
}

// ─── Mutation ───────────────────────────────────────────────────────────────

QString SavepointManager::create(const QString &label, const QString &note)
{
    if (!m_project || m_project->filePath.isEmpty() || m_project->originalData.isEmpty()
        || m_project->originalData.size() != m_project->currentData.size())
        return {};
    Savepoint sp;
    sp.id        = QUuid::createUuid().toString(QUuid::WithoutBraces);
    sp.label     = label.trimmed().isEmpty()
                       ? tr("untitled #%1").arg(m_savepoints.size() + 1)
                       : label.trimmed();
    sp.note      = note;
    sp.createdAt = QDateTime::currentDateTimeUtc();
    sp.originalDigest = Blake3::hash32(m_project->originalData);
    sp.edits     = computeEditsAgainstOriginal();
    m_savepoints.append(sp);
    const QString previousId = m_currentId;
    m_currentId = sp.id;
    if (!sidecarPath().isEmpty() && !save()) {
        m_savepoints.removeLast();
        m_currentId = previousId;
        return {};
    }
    emit savepointsChanged();
    emit currentChanged(m_currentId);
    return sp.id;
}

bool SavepointManager::switchTo(const QString &id)
{
    if (!m_project) return false;
    int idx = indexOf(id);
    if (idx < 0) return false;
    const auto &savepoint = m_savepoints[idx];
    const QByteArray restored = restoreBytes(savepoint);
    if (restored.isEmpty())
        return false;

    const QString previousId = m_currentId;
    m_currentId = id;
    if (!sidecarPath().isEmpty() && !save()) {
        m_currentId = previousId;
        return false;
    }
    if (restored != m_project->currentData) {
        const QString description = tr("Before switching to %1").arg(savepoint.label);
        m_project->snapshotVersion(description);
        m_project->clearRomUndo();
        m_project->applyRomPatches({{0, restored}}, tr("Switch tuning branch"));
    }
    emit currentChanged(m_currentId);
    return true;
}

bool SavepointManager::deleteSavepoint(const QString &id)
{
    int idx = indexOf(id);
    if (idx < 0) return false;
    const Savepoint removed = m_savepoints.takeAt(idx);
    const QString previousId = m_currentId;

    if (m_currentId == id) {
        // Pick the most recent remaining savepoint as the new current —
        // tuner's mental model is "I just deleted the active branch,
        // I'm now on whatever was last".
        m_currentId = m_savepoints.isEmpty()
                          ? QString()
                          : m_savepoints.last().id;
    }
    if (!sidecarPath().isEmpty() && !save()) {
        m_savepoints.insert(idx, removed);
        m_currentId = previousId;
        return false;
    }
    if (previousId != m_currentId)
        emit currentChanged(m_currentId);
    emit savepointsChanged();
    return true;
}

bool SavepointManager::rename(const QString &id, const QString &newLabel,
                              const QString &newNote)
{
    int idx = indexOf(id);
    if (idx < 0) return false;
    Savepoint &sp = m_savepoints[idx];
    const QString previousLabel = sp.label;
    const QString previousNote = sp.note;
    if (!newLabel.isEmpty()) sp.label = newLabel.trimmed();
    if (!newNote.isNull())   sp.note  = newNote;
    if (!sidecarPath().isEmpty() && !save()) {
        sp.label = previousLabel;
        sp.note = previousNote;
        return false;
    }
    emit savepointsChanged();
    return true;
}

// ─── Inspection ─────────────────────────────────────────────────────────────

int SavepointManager::indexOf(const QString &id) const
{
    for (int i = 0; i < m_savepoints.size(); ++i)
        if (m_savepoints[i].id == id) return i;
    return -1;
}

Savepoint SavepointManager::find(const QString &id) const
{
    int i = indexOf(id);
    return i < 0 ? Savepoint{} : m_savepoints[i];
}

// ─── Persistence ────────────────────────────────────────────────────────────

QString SavepointManager::sidecarPath() const
{
    if (!m_project) return {};
    QString path = m_project->filePath;
    if (path.isEmpty()) return {};
    QFileInfo fi(path);
    return fi.absolutePath() + "/" + fi.completeBaseName() + ".savepoints.json";
}

bool SavepointManager::save() const
{
    const QString path = sidecarPath();
    if (path.isEmpty()) return false;
    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly))
        return false;
    const QByteArray json = QJsonDocument(toJson()).toJson(QJsonDocument::Indented);
    return file.write(json) == json.size() && file.commit();
}

bool SavepointManager::load()
{
    m_savepoints.clear();
    m_currentId.clear();
    const QString path = sidecarPath();
    if (path.isEmpty()) return false;
    QFile f(path);
    if (!f.exists() || !f.open(QIODevice::ReadOnly)) return false;
    QJsonDocument doc = QJsonDocument::fromJson(f.readAll());
    if (!doc.isObject()) return false;
    return fromJson(doc.object());
}

// ─── Helpers ────────────────────────────────────────────────────────────────

QVector<ByteEdit> SavepointManager::computeEditsAgainstOriginal() const
{
    QVector<ByteEdit> edits;
    if (!m_project) return edits;
    const QByteArray &orig = m_project->originalData;
    const QByteArray &curr = m_project->currentData;
    const qint64 n = qMin<qint64>(orig.size(), curr.size());
    edits.reserve(2048);
    for (qint64 i = 0; i < n; ++i) {
        const quint8 o = static_cast<quint8>(orig[i]);
        const quint8 c = static_cast<quint8>(curr[i]);
        if (o != c) edits.append({i, o, c});
    }
    return edits;
}

QByteArray SavepointManager::restoreBytes(const Savepoint &savepoint) const
{
    const QByteArray &original = m_project->originalData;
    if (original.size() != m_project->currentData.size()
        || (!savepoint.originalDigest.isEmpty() && savepoint.originalDigest != Blake3::hash32(original)))
        return {};
    QByteArray out = original;
    for (const ByteEdit &e : savepoint.edits) {
        if (e.addr < 0 || e.addr >= original.size()
            || static_cast<quint8>(original.at(e.addr)) != e.was)
            return {};
        out[e.addr] = static_cast<char>(e.now);
    }
    return out;
}

QJsonObject SavepointManager::toJson() const
{
    QJsonObject root;
    root.insert("version", 1);
    root.insert("currentId", m_currentId);

    QJsonArray arr;
    for (const Savepoint &sp : m_savepoints) {
        QJsonObject o;
        o.insert("id",        sp.id);
        o.insert("label",     sp.label);
        o.insert("note",      sp.note);
        o.insert("createdAt", sp.createdAt.toString(Qt::ISODateWithMs));
        if (!sp.originalDigest.isEmpty())
            o.insert("originalDigest", QString::fromLatin1(sp.originalDigest.toHex()));

        QJsonArray editArr;
        for (const ByteEdit &e : sp.edits) {
            QJsonArray triplet;
            triplet.append(static_cast<double>(e.addr));
            triplet.append(static_cast<int>(e.was));
            triplet.append(static_cast<int>(e.now));
            editArr.append(triplet);
        }
        o.insert("edits", editArr);
        arr.append(o);
    }
    root.insert("savepoints", arr);
    return root;
}

bool SavepointManager::fromJson(const QJsonObject &obj)
{
    if (obj.value("version").toInt() != 1) return false;
    m_currentId = obj.value("currentId").toString();
    for (const auto &v : obj.value("savepoints").toArray()) {
        QJsonObject o = v.toObject();
        Savepoint sp;
        sp.id        = o.value("id").toString();
        sp.label     = o.value("label").toString();
        sp.note      = o.value("note").toString();
        sp.createdAt = QDateTime::fromString(o.value("createdAt").toString(),
                                             Qt::ISODateWithMs);
        sp.originalDigest = QByteArray::fromHex(o.value("originalDigest").toString().toLatin1());
        for (const auto &ev : o.value("edits").toArray()) {
            QJsonArray t = ev.toArray();
            if (t.size() < 3) continue;
            ByteEdit e;
            e.addr = static_cast<qint64>(t[0].toDouble());
            e.was  = static_cast<quint8>(t[1].toInt());
            e.now  = static_cast<quint8>(t[2].toInt());
            sp.edits.append(e);
        }
        if (!sp.id.isEmpty())
            m_savepoints.append(sp);
    }
    emit savepointsChanged();
    emit currentChanged(m_currentId);
    return true;
}
