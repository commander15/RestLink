#include "pluginmanager.h"
#include "pluginmanager_p.h"

#include <RestLink/debug.h>
#include <RestLink/abstractrequesthandler.h>
#include <RestLink/networkmanager.h>

#include <QtCore/qcoreapplication.h>
#include <QtCore/qdiriterator.h>
#include <QtCore/qdir.h>
#include <qstandardpaths.h>

namespace RestLink {

/**
 * @class PluginManager
 * @brief Manages discovery, loading, and instantiation of RestLink plugins.
 *
 * This class provides a central interface for registering and loading plugins that extend
 * RestLink's request handling capabilities. It supports optional plugin discovery, which scans
 * runtime library paths for valid RestLink plugins.
 *
 * @warning Plugin discovery is disabled by default due to security concerns: allowing arbitrary shared libraries
 * to be loaded from library paths can introduce vulnerabilities. Enabling discovery should be done
 * with caution and only in trusted environments, use enableDiscovery() to explicitly enable discovery,
 * alternatively, use the static registerPlugin() method to securely specify which plugins should be loaded by name,
 * bypassing the need for unrestricted path scanning.
 */

/**
 * @brief Constructs a new PluginManager instance.
 */
PluginManager::PluginManager()
    : d_ptr(new PluginManagerPrivate)
{
    NetworkManager::loadNetworkSchemes();
}

/**
 * @brief Destroys the PluginManager instance.
 */
PluginManager::~PluginManager()
{
}

QList<Plugin *> PluginManager::loadedPlugins()
{
    return internal()->loadedPlugins;
}

/**
 * @brief Discover and load all available plugins according to mode policies.
 * @return The list of loaded plugins.
 */
QStringList PluginManager::loadAvailablePlugins(LoadMode mode)
{
    return loadPlugins(qApp->libraryPaths(), mode);
}

QStringList PluginManager::loadPlugins(const QStringList &searchPaths, LoadMode mode)
{
    QStringList names;

    for (const QString &path : searchPaths) {
        QDirIterator it(path, QDir::Files, QDirIterator::Subdirectories);
        while (it.hasNext()) {
            const QString file = it.next();
            if (!QLibrary::isLibrary(file))
                continue;

            Plugin *plugin = nullptr;
            if (loadPlugin(file, mode, &plugin))
                names.append(plugin->name());
        }
    }

    return names;
}

/**
 * @brief Load a RestLink plugin according to mode policy.
 * @return True if the plugin has been loaded, False otherwise
 */
bool PluginManager::loadPlugin(const QString &name, LoadMode mode, Plugin **plugin)
{
    PluginLoader loader(name, static_cast<PluginLoader::LoadMode>(mode));

    // If fail to load
    if (!loader.loaded()) {
        restlinkWarning() << loader.errorString();
        return false;
    }

    PluginManagerPrivate *d = internal();

    // If the plugin is already loaded, we do nothing
    auto it = std::find_if(d->loadedPlugins.cbegin(), d->loadedPlugins.cend(), [&loader](Plugin *loaded) {
        return loaded->uuid() == loader.plugin()->uuid();
    });
    if (it != d->loadedPlugins.cend())
        return true;

    // We create an handler from the plugin
    AbstractRequestHandler *handler = loader.handler();

    // We retrieve supported schemes
    const QStringList handlerSchemes = handler->supportedSchemes();

    // We block HTTP/HTTPS plugins
    if (handlerSchemes.contains("http", Qt::CaseInsensitive)) {
        restlinkWarning() << "an HTTP/HTTPS handler has been detected on '" << loader.plugin()->name()
        << "' plugin, this is unsuported for security reasons";
        return false;
    }

    // We try to register the handler
    switch (NetworkManager::registerHandler(handler)) {
    case NetworkManager::InvalidHandlerRegistrationError:
        restlinkWarning() << "can't register plugin " + name + ", NetworkManager refuses it, seems that the plugin handler is faulty";
        return false;

    case NetworkManager::HandlerAlreadyRegisteredError:
        restlinkWarning() << "can't register plugin " + name + ", NetworkManager refuses it, may be it's a duplicate";
        return false;

    case NetworkManager::HandlerSchemesAlreadyExistsError:
        restlinkWarning() << "can't register plugin " + name + ", NetworkManager refuses it, one of it schemes is already provided elsewhere";
        return false;

    case NetworkManager::NoHandlerRegistrationError:
        break;
    }

    loader.commit();
    if (plugin != nullptr)
        *plugin = loader.plugin();

    d->loadedPlugins.append(loader.plugin());
    NetworkManager::registerHandler(loader.handler());
    restlinkInfo() << loader.plugin()->name() << " plugin version " << loader.plugin()->version()
                   << " loaded, supported schemes: " << handlerSchemes.join(", ");

    return true;
}

PluginManagerPrivate *PluginManager::internal()
{
    static QScopedPointer<PluginManager> manager;
    if (!manager)
        manager.reset(new PluginManager);
    return manager->d_ptr.get();
}

PluginManagerPrivate::~PluginManagerPrivate()
{
    while (!loadedPlugins.isEmpty())
        delete loadedPlugins.takeFirst();
}

PluginLoader::PluginLoader(const QString &name, LoadMode mode)
{
    load(name, mode);
}

PluginLoader::~PluginLoader()
{
    if (m_registered)
        return;

    if (m_handler != nullptr)
        delete m_handler;

    if (m_loader.isLoaded())
        m_loader.unload();
}

bool PluginLoader::load(const QString &name, LoadMode mode)
{
    m_loader.setFileName(name);
    if (!m_loader.load()) {
        m_errorStr = "Failed to load plugin: " + name + ' ' + m_loader.errorString();
        return false;
    }

    if (!checkMetadata(m_loader.metaData(), mode, m_errorStr)) {
        m_loader.unload();
        return false;
    }

    m_plugin = reinterpret_cast<Plugin *>(m_loader.instance());
    if (m_plugin == nullptr) {
        m_errorStr = "Invalid plugin interface for: " + name;
        m_loader.unload();
        return false;
    }

    m_handler = m_plugin->createHandler(qApp);
    if (m_handler == nullptr) {
        m_errorStr = name + " plugin can't produce a valid handler";
        m_loader.unload();
        return false;
    }

    return true;
}

bool PluginLoader::checkMetadata(const QJsonObject &meta, LoadMode mode, QString &errorString) const
{
    const QString pluginId = meta.value("IID").toString();

    // Checking if an id has been provided
    if (pluginId.isEmpty()) {
        errorString = "";
        return false;
    }

    // Checking if plugin id match the waited one (safe mode)
    if (pluginId != RESTLINK_PLUGIN_IID && mode == SafeMode) {
        errorString = "Pluging reported IID didn't match RestLink one";
        return false;
    }

    const QString name = meta.value("name").toString();

    // Checking reported plugin name (safe mode)
    if (name.isEmpty() && mode == SafeMode) {
        errorString = "A plugin without IID has been detected and can't be loaded"
                      + (name.isEmpty() ? "" : ", reported its name as: " + name);
        return false;
    }

    // Everything fine !
    return true;
}

} // namespace RestLink
