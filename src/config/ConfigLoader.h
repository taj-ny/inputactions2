#pragma once

#include <QDBusConnection>
#include <QFuture>
#include <QObject>
#include <QString>
#include <memory>

namespace InputActions
{

class Config;

class ConfigLoader : public QObject
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "dev.taj-ny.inputactions.ConfigLoader")

public:
    ConfigLoader();
    ~ConfigLoader();

    static ConfigLoader &instance();
    static void destroyInstance();

    /**
     * The returned future never fails.
     */
    QFuture<void> load();

public Q_SLOTS:
    Q_NOREPLY void load(const QDBusMessage &message);

private:
    QFuture<void> doLoad();

    QFuture<void> m_currentFuture;
    Config *m_currentConfig{};

    QDBusConnection m_bus;

    inline static std::shared_ptr<ConfigLoader> s_instance;
};

}