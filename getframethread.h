#ifndef GETFRAMETHREAD_H
#define GETFRAMETHREAD_H

#include <QObject>
#include <QThread>
#include <QMutex>
#include <QDebug>
#include "GenICam/StreamSource.h"
#include "GenICam/Frame.h"
#include "cFrameInfo.h"

using namespace Dahua::GenICam;
using namespace Dahua::Infra;

class GetFrameThread : public QObject
{
    Q_OBJECT

public:
    explicit GetFrameThread(IStreamSourcePtr & streamSptr, QObject *parent = 0);

signals:
    void sendFrame(CFrameInfo frameInfo);
public slots:
    void doWork();
    void stop();
private:
    QMutex m_Mutex;
    bool isStop;

    //流对象指针
    IStreamSourcePtr m_streamSptr;

    //获取帧信息函数
    bool getCFrameInfo(const CFrame& mframe, CFrameInfo& frameInfo);
};

#endif // GETFRAMETHREAD_H
