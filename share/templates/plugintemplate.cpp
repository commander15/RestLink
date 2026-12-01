#include <RestLink/plugin.h>
#include <RestLink/server.h>

#include "@WORKER_HEADER_FILE@"

class @PLUGIN_CLASS_NAME@ final : public RestLink::Plugin
{
    Q_OBJECT

    Q_PLUGIN_METADATA(IID RESTLINK_PLUGIN_IID FILE "metadata.json")

public:
    explicit @PLUGIN_CLASS_NAME@(QObject *parent = nullptr)
        : RestLink::Plugin(parent) {}

    RestLink::AbstractRequestHandler *createHandler(QObject *parent) override
    {
        using namespace RestLink;

        QStringList schemes;
        // Populate supported schemes here !

        return Server::create<@WORKER_CLASS_NAME@>(QStringLiteral("@PLUGIN_CLASS_NAME@"), schemes, parent);
    }
};

#include "@PLUGIN_FILENAME_BASE@.moc"
