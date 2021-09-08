#ifndef DISPLAYFRAMETHREAD_H
#define DISPLAYFRAMETHREAD_H

#define DEFAULT_FPS 100

#include <QApplication>
#include <QObject>
#include <QThread>
#include <QMutex>
#include <QDebug>
#include <QImage>
#include <QPixmap>
#include "GenICam/StreamSource.h"
#include "GenICam/Frame.h"
#include "Media/ImageConvert.h"

#include "AcquisitionMode.h"
#include "cFrameInfo.h"
#include "cframeinfolist.h"

using namespace Dahua::GenICam;
using namespace Dahua::Infra;

class DisplayFrameThread : public QObject
{
    Q_OBJECT

public:
    DisplayFrameThread(AcquisitionMode acquisitionMode, CFrameInfolist * cFrameInfolist, QObject *parent = 0);

private:
    QMutex m_Mutex;
    bool isStop;

    //采集方式
    AcquisitionMode d_AcquisitionMode;

    //图片信息列表指针
    CFrameInfolist *d_cFrameInfolist;

    //显示控制函数
    bool displayControl(CFrameInfo& frameInfo);

    /* 控制显示帧率 */
    int currentFPS;                             //当前帧率
    uint64_t current_Time;                      //当前时间
    uint64_t last_Time;                         //上一次时间
    uint64_t diff_Time;                         //差值

signals:
    // 显示图像的信号
    bool signalShowImage(uint8_t* pRgbFrameBuf, int nWidth, int nHeight, uint64_t nPixelFormat);

public slots:
    void doWork();
    void stop();

    //帧率设置函数
    void DisplayFPSSet(int fps);
};

#endif // DISPLAYFRAMETHREAD_H
