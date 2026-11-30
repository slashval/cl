/**
 * @file CliBridge.h
 * @brief Process bridge connecting Qt6 Chrome Tools widgets to the cl_toolkit Python backend.
 */

#pragma once

#include <QJsonObject>
#include <QObject>
#include <QString>

/**
 * @class CliBridge
 * @brief Executes structured JSON operations against @c cl_toolkit.qt_bridge.
 */
class CliBridge : public QObject {
    Q_OBJECT

public:
    /**
     * @brief Constructs a bridge anchored to the project root directory.
     * @param rootDir Absolute path to the Chrome Lamented project workspace.
     */
    explicit CliBridge(QString rootDir, QObject* parent = nullptr);

    /** @brief Returns the project root directory path. */
    const QString& rootDir() const { return m_rootDir; }

    /**
     * @brief Calls a named operation in @c cl_toolkit.qt_bridge with a JSON payload.
     * @param op Operation name (for example, @c "area_load" or @c "dialog_save").
     * @param payload JSON object passed via stdin.
     * @param errorOut Optional pointer receiving a human-readable error message on failure.
     * @return Parsed JSON object returned by the backend, or an empty object on error.
     */
    QJsonObject call(const QString& op, const QJsonObject& payload = QJsonObject(), QString* errorOut = nullptr) const;

signals:
    void historyChanged(const QJsonObject& hist) const;

private:
    QString m_rootDir;
};
