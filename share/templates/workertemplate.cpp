#include "@WORKER_FILENAME_BASE@.h"

#include <RestLink/serverrequest.h>
#include <RestLink/serverresponse.h>

@WORKER_CLASS_NAME@::@WORKER_CLASS_NAME@()
    : RestLink::AbstractServerWorker(Synchronous)
{}

@WORKER_CLASS_NAME@::~@WORKER_CLASS_NAME@()
{}

void @WORKER_CLASS_NAME@::processStandardRequest(const RestLink::ServerRequest &request, RestLink::ServerResponse *response)
{
    response->setHttpStatusCode(200);
    response->setHeaders({});
    response->setBody({});
    response->complete(); // Don't forget to call this so the response get routed back
}

bool @WORKER_CLASS_NAME@::init()
{
    // Initialize persistent connections or other resources here !
    return true;
}

void @WORKER_CLASS_NAME@::cleanup()
{
    // Cleanup resources before stopping the worker !
}

bool @WORKER_CLASS_NAME@::maintain()
{
    // Periodic checks or routine tasks goes there !
    return true;
}

void *@WORKER_CLASS_NAME@::requestDataSource(const RestLink::ServerRequest &request)
{
    // Provide a data source based on request url or headers
    return nullptr;
}

void @WORKER_CLASS_NAME@::clearDataSource(const RestLink::ServerRequest &request, void *source)
{
    // Destroy the data source that is no more needed
    Q_UNUSED(source);
}

