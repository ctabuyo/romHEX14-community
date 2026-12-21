/*
 * This file is part of romHEX14.
 * Copyright (C) 2026 Cristian Tabuyo <contact@romhex14.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "projectregistry.h"
#include "project.h"
#include <QStandardPaths>
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QSaveFile>
#include <algorithm>

ProjectRegistry &ProjectRegistry::instance()
{
    static ProjectRegistry inst;
    return inst;
}

ProjectRegistry::ProjectRegistry()
{
    load();
}

QString ProjectRegistry::defaultProjectDir()
{
    QString base = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    return base + "/projects";
}

QString ProjectRegistry::registryPath() const
{
    QString base = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    return base + "/registry.json";
}

void ProjectRegistry::load()
{
    QFile f(registryPath());
    if (!f.open(QIODevice::ReadOnly)) return;

    QJsonArray arr = QJsonDocument::fromJson(f.readAll()).array();
    m_entries.clear();
    for (const auto &v : arr) {
        QJsonObject o = v.toObject();
        ProjectEntry e;
        e.path       = o["path"].toString();
        e.name       = o["name"].toString();
        e.brand      = o["brand"].toString();
        e.model      = o["model"].toString();
        e.ecuType    = o["ecuType"].toString();
        e.clientName = o["clientName"].toString();
        e.createdAt  = QDateTime::fromString(o["createdAt"].toString(), Qt::ISODate);
        e.changedAt  = QDateTime::fromString(o["changedAt"].toString(), Qt::ISODate);
        e.hasA2L     = o["hasA2L"].toBool();
        e.customName = o["customName"].toBool();
        if (!e.path.isEmpty())
            m_entries.append(e);
    }
}

bool ProjectRegistry::save() const
{
    QString base = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(base);

    QSaveFile f(registryPath());
    if (!f.open(QIODevice::WriteOnly)) return false;

    QJsonArray arr;
    for (const auto &e : m_entries) {
        QJsonObject o;
        o["path"]       = e.path;
        o["name"]       = e.name;
        o["brand"]      = e.brand;
        o["model"]      = e.model;
        o["ecuType"]    = e.ecuType;
        o["clientName"] = e.clientName;
        o["createdAt"]  = e.createdAt.toString(Qt::ISODate);
        o["changedAt"]  = e.changedAt.toString(Qt::ISODate);
        o["hasA2L"]     = e.hasA2L;
        o["customName"] = e.customName;
        arr.append(o);
    }
    const QByteArray data = QJsonDocument(arr).toJson();
    return f.write(data) == data.size() && f.commit();
}

static void updateEntry(ProjectEntry &entry, const Project *project)
{
    if (!entry.customName) entry.name = project->displayName();
    entry.brand      = project->brand;
    entry.model      = project->model;
    entry.ecuType    = project->ecuType;
    entry.clientName = project->clientName;
    entry.createdAt  = project->createdAt;
    entry.changedAt  = project->changedAt;
    entry.hasA2L     = !project->a2lContent.isEmpty();
}

void ProjectRegistry::registerProject(const QString &path, const Project *proj)
{
    for (auto &e : m_entries) {
        if (e.path == path) {
            updateEntry(e, proj);
            save();
            emit changed();
            return;
        }
    }
    // New entry — prepend so most-recent appears first
    ProjectEntry e;
    e.path = path;
    updateEntry(e, proj);
    m_entries.prepend(e);
    save();
    emit changed();
}

void ProjectRegistry::unregisterProject(const QString &path)
{
    m_entries.erase(
        std::remove_if(m_entries.begin(), m_entries.end(),
                       [&path](const ProjectEntry &e){ return e.path == path; }),
        m_entries.end());
    save();
    emit changed();
}

bool ProjectRegistry::renameProject(const QString &path, const QString &newName)
{
    for (auto &e : m_entries) {
        if (e.path == path) {
            const QString previousName = e.name;
            const bool previousCustomName = e.customName;
            e.name = newName;
            e.customName = true;
            if (!save()) {
                e.name = previousName;
                e.customName = previousCustomName;
                return false;
            }
            emit changed();
            return true;
        }
    }
    return false;
}

bool ProjectRegistry::relocateProject(const QString &oldPath, const QString &newPath,
                                      const Project *project)
{
    const auto registryBefore = m_entries;
    auto source = std::find_if(m_entries.begin(), m_entries.end(), [&oldPath](const ProjectEntry &e) {
        return e.path == oldPath;
    });
    if (source == m_entries.end()) return false;
    auto destination = std::find_if(m_entries.begin(), m_entries.end(), [&newPath](const ProjectEntry &e) {
        return e.path == newPath;
    });
    if (destination == m_entries.end() || destination == source) {
        source->path = newPath;
        updateEntry(*source, project);
    } else {
        if (source->customName && !destination->customName) {
            destination->name = source->name;
            destination->customName = true;
        }
        updateEntry(*destination, project);
        m_entries.erase(source);
    }
    if (!save()) {
        m_entries = registryBefore;
        return false;
    }
    emit changed();
    return true;
}
