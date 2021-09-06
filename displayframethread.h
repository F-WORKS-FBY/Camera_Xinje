#ifndef DISPLAYFRAMETHREAD_H
#define DISPLAYFRAMETHREAD_H

#include <QObject>
#include <QThread>
#include <QMutex>
#include <QDebug>
#include "GenICam/StreamSource.h"
#include "GenICam/Frame.h"
//#include "cFrameInfo.h"

using namespace Dahua::GenICam;
using namespace Dahua::Infra;

class DisplayFrameThread : public QObject
{
    Q_OBJECT

public:
    DisplayFrameThread();
};

#endif // DISPLAYFRAMETHREAD_H
