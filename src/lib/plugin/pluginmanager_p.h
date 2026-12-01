#ifndef RESTLINK_PLUGINMANAGER_P_H
#define RESTLINK_PLUGINMANAGER_P_H

#include <QtCore/qlist.h>
#include <QtCore/qpluginloader.h>

namespace RestLink {

class AbstractRequestHandler;
class Plugin;

class PluginManagerPrivate
{
public:
    ~PluginManagerPrivate();

    QList<Plugin *> loadedPlugins;
    QPluginLoader m_loader;
};

class PluginLoader
{
public:
    enum LoadMode { SafeMode, UnsafeMode };

    PluginLoader(const QString &name, LoadMode mode);
    ~PluginLoader();

    AbstractRequestHandler *handler() const { return m_handler; }
    Plugin *plugin() const { return m_plugin; }

    bool loaded() const { return m_plugin != nullptr; }
    QString errorString() const { return m_errorStr; }

    void commit() { m_registered = true; }

private:
    bool load(const QString &name, LoadMode mode);
    bool checkMetadata(const QJsonObject &meta, LoadMode mode, QString &errorString) const;

    Plugin *m_plugin = nullptr;
    AbstractRequestHandler *m_handler = nullptr;
    bool m_registered = false;

    QString m_errorStr;
    QPluginLoader m_loader;
};

}

#endif // RESTLINK_PLUGINMANAGER_P_H
