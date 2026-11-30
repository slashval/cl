/**
 * @file CliBridge.cpp
 * @brief Implementation of CliBridge JSON process invocation.
 */

#include "CliBridge.h"

#include <QDir>
#include <QJsonDocument>
#include <QProcess>
#include <QProcessEnvironment>

CliBridge::CliBridge(QString rootDir, QObject* parent)
    : QObject(parent)
    , m_rootDir(std::move(rootDir))
{
}

QJsonObject CliBridge::call(const QString& op, const QJsonObject& payload, QString* errorOut) const
{
    QProcess proc;
    QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
    env.insert("PYTHONPATH", QDir(m_rootDir).filePath("tools"));
    proc.setProcessEnvironment(env);
    proc.setWorkingDirectory(m_rootDir);

    proc.start("python3", {"-m", "cl_toolkit.qt_bridge", op});
    if (!proc.waitForStarted(5000)) {
        if (errorOut) *errorOut = QStringLiteral("Failed to start Python bridge.");
        return {};
    }

    const QByteArray input = QJsonDocument(payload).toJson(QJsonDocument::Compact);
    proc.write(input);
    proc.closeWriteChannel();

    if (!proc.waitForFinished(30000)) {
        proc.kill();
        if (errorOut) *errorOut = QStringLiteral("Bridge operation '%1' timed out.").arg(op);
        return {};
    }

    if (proc.exitCode() != 0) {
        if (errorOut) {
            *errorOut = QString::fromUtf8(proc.readAllStandardError()).trimmed();
            if (errorOut->isEmpty()) {
                *errorOut = QStringLiteral("Bridge operation '%1' exited with code %2.").arg(op).arg(proc.exitCode());
            }
        }
        return {};
    }

    const QByteArray rawOut = proc.readAllStandardOutput();
    QJsonParseError parseErr;
    const QJsonDocument doc = QJsonDocument::fromJson(rawOut, &parseErr);
    if (parseErr.error != QJsonParseError::NoError || !doc.isObject()) {
        if (errorOut) *errorOut = QStringLiteral("Invalid JSON response for '%1': %2").arg(op, parseErr.errorString());
        return {};
    }
    const QJsonObject obj = doc.object();
    if (obj.contains(QStringLiteral("_history"))) {
        emit historyChanged(obj.value(QStringLiteral("_history")).toObject());
    } else if (op == QStringLiteral("history_undo") || op == QStringLiteral("history_redo") || op == QStringLiteral("history_status")) {
        emit historyChanged(obj);
    }
    return obj;
}
