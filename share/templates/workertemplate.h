#ifndef @WORKER_FILE_GUARD@
#define @WORKER_FILE_GUARD@

#include <RestLink/abstractserverworker.h>

class @WORKER_CLASS_NAME@ final : public RestLink::AbstractServerWorker
{
public:
    @WORKER_CLASS_NAME@();
    ~@WORKER_CLASS_NAME@();
    
    void processStandardRequest(const RestLink::ServerRequest &request, RestLink::ServerResponse *response) override;

protected:
    bool init() override;
    void cleanup() override;
    bool maintain() override;
    void *requestDataSource(const RestLink::ServerRequest &request) override;
    void clearDataSource(const RestLink::ServerRequest &request, void *source) override;
};

#endif // @WORKER_FILE_GUARD@
