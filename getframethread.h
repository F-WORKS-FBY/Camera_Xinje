#ifndef GETFRAMETHREAD_H
#define GETFRAMETHREAD_H

#include <QObject>
#include <QThread>
#include <QMutex>
#include <QDebug>
#include "GenICam/System.h"
#include "GenICam/StreamSource.h"
#include "GenICam/Frame.h"

#include "AcquisitionMode.h"
#include "cFrameInfo.h"
#include "cframeinfolist.h"

using namespace Dahua::GenICam;
using namespace Dahua::Infra;

class GetFrameThread : public QObject
{
    Q_OBJECT

public:
    explicit GetFrameThread(AcquisitionMode acquisitionMode
                            , IStreamSourcePtr & streamSptr
                            , CFrameInfolist * cFrameInfolist
                            , QObject *parent = 0);

private:
    QMutex m_Mutex;
    bool isStop;

    //采集方式
    AcquisitionMode g_AcquisitionMode;

    //流对象指针
    IStreamSourcePtr g_streamSptr;
    //图片信息列表指针
    CFrameInfolist *g_cFrameInfolist;

    //获取帧信息函数
    bool getCFrameInfo(const CFrame& mframe, CFrameInfo& frameInfo);
    //将图片信息存入图片信息缓存区函数
    bool storageCFrameInfo(const CFrameInfo& frameInfo);

public slots:
    void doWork();
    void stop();
};

#endif // GETFRAMETHREAD_H
