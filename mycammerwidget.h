#ifndef MYCAMMERWIDGET_H
#define MYCAMMERWIDGET_H

#define DEFAULT_FPS 50
#include <QWidget>
#include <QThread>
#include "GenICam/System.h"
#include "GenICam/StreamSource.h"
#include "GenICam/Frame.h"
#include "Media/ImageConvert.h"
#include "Infra/Thread.h"
#include "cFrameInfo.h"
#include "getframethread.h"
#include <list>

QT_BEGIN_NAMESPACE
namespace Ui { class MyCammerWidget; }
QT_END_NAMESPACE

using namespace std;
using namespace Dahua::GenICam;
using namespace Dahua::Infra;

class MyCammerWidget : public QWidget
{
    Q_OBJECT

public:
    MyCammerWidget(QWidget *parent = nullptr);
    ~MyCammerWidget();

    /* 枚举采集方式 */
    enum EAcquisitionType
    {
        Continuous = 0,	    // 连续采集
        SingleFrame = 1,	// 单图像采集
    }currentAcquisitionType;

    //设置当前相机
    void SetCamera(const QString& strKey);
    //切换采集方式
    bool CameraChangeAcquisition(EAcquisitionType AcquisitionType);
    //打开相机
    bool CameraOpen();
    //关闭相机
    bool CameraClose();
    //开始采集
    bool CameraStart();
    //停止采集
    bool CameraStop();

    //获取帧信息函数
    void FrameInfoCallback(const CFrameInfo& frameInfo);
    //显示线程
    void DisplayThreadProc(Dahua::Infra::CThreadLite& lite);
    //帧率设置函数
    void FPSSet(int fps);
    //显示控制函数
    bool displayControl(CFrameInfo& frameInfo);
    //相机信息列表存入函数
    void CFrameInfoListPushBack(const CFrameInfo& frameInfo);
    //取出图片信息函数
    void CFrameInfoListGet(CFrameInfo& frameInfo);

    // 窗口关闭响应函数
    void closeEvent(QCloseEvent * event);

private:
    Ui::MyCammerWidget *ui;

    ICameraPtr m_CameraPtr;							//当前相机指针
    IStreamSourcePtr m_StreamSPtr;				    //流对象指针
    TVector<ICameraPtr> vCameraPtrList;             //相机列表

    GetFrameThread *myThread;       //抓图线程
    QThread *thread1 ;
    void stopGetFrameThread();      //退出抓图线程函数

    CThreadLite m_thdDisplayThread;	//显示线程

    list<CFrameInfo> CFrameInfoList;           //图片信息缓冲列表

    volatile bool stopped;                     //抓图线程停止标志
    /* 控制显示帧率 */
    int currentFPS;                             //当前帧率
    uint64_t current_Time;                      //当前时间
    uint64_t last_Time;                         //上一次时间
    uint64_t diff_Time;                         //差值

private slots:
    // 显示一帧图像
    bool ShowImage(uint8_t* pRgbFrameBuf, int nWidth, int nHeight, uint64_t nPixelFormat);
signals:
    // 显示图像的信号，在displayThread中发送该信号，在主线程中显示
    bool signalShowImage(uint8_t* pRgbFrameBuf, int nWidth, int nHeight, uint64_t nPixelFormat);
};
#endif // MYCAMMERWIDGET_H
