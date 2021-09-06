#include "mycammerwidget.h"
#include "ui_mycammerwidget.h"
#include <QDebug>

MyCammerWidget::MyCammerWidget(QWidget *parent)
    : QWidget(parent)
    , currentAcquisitionType(Continuous)
    , ui(new Ui::MyCammerWidget)
    , m_thdDisplayThread(CThreadLite::ThreadProc(&MyCammerWidget::DisplayThreadProc, this), "Display")
    , currentFPS(DEFAULT_FPS)
    , current_Time(0)
    , last_Time(0)
    , diff_Time(0)
{
    ui->setupUi(this);

    //注册自定义数据类型
    qRegisterMetaType<uint64_t>("uint64_t");
    connect(this, SIGNAL(signalShowImage(uint8_t*, int, int, uint64_t)), this, SLOT(ShowImage(uint8_t*, int, int, uint64_t)));

    // 启动显示线程
    if (!m_thdDisplayThread.isThreadOver())
    {
        m_thdDisplayThread.destroyThread();
    }
    m_thdDisplayThread.createThread();

}

MyCammerWidget::~MyCammerWidget()
{
    //关闭取流线程
    if(thread1->isRunning())
    {
        //终止抓图线程
        stopGetFrameThread();
    }
    //关闭显示线程
    if (!m_thdDisplayThread.isThreadOver())
    {
        m_thdDisplayThread.destroyThread();
    }

    delete ui;
}

//退出抓图线程函数
void MyCammerWidget::stopGetFrameThread()
{
qDebug() << "111";
    //断开图片信息传递槽函数
    disconnect(myThread, &GetFrameThread::sendFrame, this, &MyCammerWidget::FrameInfoCallback);
qDebug() << "222";
    //停止捕获图像
    if(myThread)
    {
qDebug() << "333";
        myThread->stop();
qDebug() << "444";
    }
qDebug() << "555";
    //退出捕获图像线程
    thread1->quit();
qDebug() << "666";
}

//设置相机
void MyCammerWidget::SetCamera(const QString& strKey)
{
    CSystem &systemObj = CSystem::getInstance();
    m_CameraPtr = systemObj.getCameraPtr(strKey.toStdString().c_str());
}

// 切换采集方式
bool MyCammerWidget::CameraChangeAcquisition(EAcquisitionType AcquisitionType)
{
    if (NULL == m_CameraPtr)
    {
        printf("Change Acquisition fail. No camera or camera is not connected.\n");
        return false;
    }

    if (SingleFrame == AcquisitionType)
    {
        //设置采集模式
        CEnumNode nodeAcquisitionMode(m_CameraPtr, "AcquisitionMode");
        if (false == nodeAcquisitionMode.isValid())
        {
            printf("get AcquisitionMode node fail.\n");
            return false;
        }
        if (false == nodeAcquisitionMode.setValueBySymbol("SingleFrame"))
        {
            printf("set AcquisitionMode value = SingleFrame fail.\n");
            return false;
        }
        currentAcquisitionType = SingleFrame;
    }
    else if (Continuous == AcquisitionType)
    {
        //设置采集模式
        CEnumNode nodeAcquisitionMode(m_CameraPtr, "AcquisitionMode");
        if (false == nodeAcquisitionMode.isValid())
        {
            printf("get AcquisitionMode node fail.\n");
            return false;
        }
        if (false == nodeAcquisitionMode.setValueBySymbol("Continuous"))
        {
            printf("set AcquisitionMode value = Continous fail.\n");
            return false;
        }
        currentAcquisitionType = Continuous;
    }

    return true;
}

//打开相机
bool MyCammerWidget::CameraOpen()
{
    if (NULL == m_CameraPtr)
    {
        printf("connect camera fail. No camera.\n");
        return false;
    }

    if (true == m_CameraPtr->isConnected())
    {
        printf("camera is already connected.\n");
        return true;
    }

    if (false == m_CameraPtr->connect())
    {
        printf("connect camera fail.\n");
        return false;
    }

    return true;
}

// 关闭相机
bool MyCammerWidget::CameraClose()
{
    if (NULL == m_CameraPtr)
    {
        printf("disconnect camera fail. No camera.\n");
        return false;
    }

    if (false == m_CameraPtr->isConnected())
    {
        printf("camera is already disconnected.\n");
        return true;
    }

    if (false == m_CameraPtr->disConnect())
    {
        printf("disconnect camera fail.\n");
        return false;
    }
qDebug() << "CameraClose*****************";
    return true;
}

//开始采集图像流(getframe)
bool MyCammerWidget::CameraStart()
{
    if (NULL == m_StreamSPtr)
    {
        m_StreamSPtr = CSystem::getInstance().createStreamSource(m_CameraPtr);
    }

    if (NULL == m_StreamSPtr)
    {
        return false;
    }

    if (m_StreamSPtr->isGrabbing())
    {
        return true;
    }

    if (!m_StreamSPtr->startGrabbing())
    {
        return false;
    }

    //创建捕获图像线程
    myThread = new GetFrameThread(m_StreamSPtr);
    thread1 = new QThread;

    //绑定信号和槽
    connect(thread1, SIGNAL(started()), myThread, SLOT(doWork()));
    connect(thread1, SIGNAL(finished()), myThread, SLOT(deleteLater()));
    //接收子线程发来的数据
    connect(myThread, &GetFrameThread::sendFrame, this, &MyCammerWidget::FrameInfoCallback);
    //开启线程
    myThread->moveToThread(thread1);
    thread1->start();
qDebug() << "thread1_Start";
    return true;
}

//停止采集
bool MyCammerWidget::CameraStop()
{
qDebug() << "stop*****************";
    if (m_StreamSPtr != NULL)
    {
qDebug() << "xxx";
        //流指针停止抓流
        m_StreamSPtr->stopGrabbing();
qDebug() << "yyy";
        //关闭取流线程
        if(thread1->isRunning())
        {

qDebug() << "zzz";
            //终止抓图线程
            stopGetFrameThread();
qDebug() << "nnn";
        }
qDebug() << "mmm";
        m_StreamSPtr.reset();
    }
qDebug() << "ooo";

    /* 清空显示队列 */
    CFrameInfoList.clear();

    return true;
}

//图片信息存入缓冲列表函数
void MyCammerWidget::CFrameInfoListPushBack(const CFrameInfo& frameInfo)
{
    CFrameInfoList.push_back(frameInfo);
}

//取出图片信息函数
void MyCammerWidget::CFrameInfoListGet(CFrameInfo& frameInfo)
{
    frameInfo = CFrameInfoList.front();
    CFrameInfoList.pop_front();
}

//取流回调函数
void MyCammerWidget::FrameInfoCallback(const CFrameInfo& frameInfo)
{
qDebug() << "FrameInfoCallback :";
    CFrameInfo mframeInfo = frameInfo;
qDebug() << QThread::currentThreadId();
    //队列大小大于10则挤出开头项
    if (CFrameInfoList.size() > 10)
    {
        CFrameInfo frameOld;
        CFrameInfoListGet(frameOld);
        free(frameOld.m_pImageBuf);
    }

    //放入图片帧信息
    CFrameInfoListPushBack(mframeInfo);
}

//显示线程
void MyCammerWidget::DisplayThreadProc(Dahua::Infra::CThreadLite& lite)
{
    while (lite.looping())
    {
        CFrameInfo frameInfo;
        //显示控制函数
        if(!displayControl(frameInfo))
        {
            /* 释放内存 */
            free(frameInfo.m_pImageBuf);
            continue;
        }

        /* mono8格式可不做转码，直接显示，其他格式需要经过转码才能显示 */
        if (Dahua::GenICam::gvspPixelMono8 == frameInfo.m_ePixelType)
        {
            //显示线程中发送显示信号，在主线程中显示图像
            emit signalShowImage(frameInfo.m_pImageBuf, frameInfo.m_nWidth, frameInfo.m_nHeight, frameInfo.m_ePixelType);

        }
        else
        {
            /* 转码 */uint8_t *pRGBbuffer = NULL;
            int nRgbBufferSize = 0;
            nRgbBufferSize = frameInfo.m_nWidth * frameInfo.m_nHeight * 3;
            pRGBbuffer = (uint8_t *)malloc(nRgbBufferSize);
            if (pRGBbuffer == NULL)
            {
                /* 释放内存 */
                free(frameInfo.m_pImageBuf);
                printf("RGBbuffer malloc failed.\n");
                continue;
            }
            //存储转换图片属性的结构体
            IMGCNV_SOpenParam openParam;
            openParam.width = frameInfo.m_nWidth;
            openParam.height = frameInfo.m_nHeight;
            openParam.paddingX = frameInfo.m_nPaddingX;
            openParam.paddingY = frameInfo.m_nPaddingY;
            openParam.dataSize = frameInfo.m_nBufferSize;
            openParam.pixelForamt = frameInfo.m_ePixelType;

            //转换成RGB24，返回转换情况
            IMGCNV_EErr status = IMGCNV_ConvertToRGB24(frameInfo.m_pImageBuf, &openParam, pRGBbuffer, &nRgbBufferSize);
            if (IMGCNV_SUCCESS != status)
            {
                /* 释放内存 */
                printf("IMGCNV_ConvertToRGB24 failed.\n");
                free(frameInfo.m_pImageBuf);
                free(pRGBbuffer);
                return;
            }
            /* 释放内存 */
            free(frameInfo.m_pImageBuf);

            //显示线程中发送显示信号，在主线程中显示图像
            emit signalShowImage(pRGBbuffer, openParam.width, openParam.height, openParam.pixelForamt);
        }
    }
}

//帧率设置函数
void MyCammerWidget::FPSSet(int fps)
{
    currentFPS = fps;
}

//显示控制函数
bool MyCammerWidget::displayControl(CFrameInfo& frameInfo)
{
    //若采集模式为单次采集则必定显示
    if(SingleFrame == currentAcquisitionType)
    {
        if (CFrameInfoList.size() == 0)
        {
            return false;
        }
        else
        {
            CFrameInfoListGet(frameInfo);
            return true;
        }
    }
    else if(Continuous == currentAcquisitionType)
    {
        //若缓冲列表数小于5则不显示
        if (CFrameInfoList.size() < 5)
        {
            return false;
        }

        CFrameInfoListGet(frameInfo);
        //计算最大时间差
        uint64_t displayInterval = 1000 * 1000 * 1000 / currentFPS;
        //获取当前帧时间
        current_Time = frameInfo.m_nTimeStamp;
        //计算和上次显示帧的时间差
        diff_Time = current_Time - last_Time;
        //判断时间差，若时间差小于最大时间差则不显示
        if(diff_Time < displayInterval)
        {
            return false;
        }

        //如果时间差大于想要的时间差，则该帧为显示帧
        last_Time = current_Time;
        return true;
    }
}

//显示图片
bool MyCammerWidget::ShowImage(uint8_t* pRgbFrameBuf, int nWidth, int nHeight, uint64_t nPixelFormat)
{
    QImage image;
    if (NULL == pRgbFrameBuf ||
        nWidth == 0 ||
        nHeight == 0)
    {
        printf("%s image is invalid.\n", __FUNCTION__);
        return false;
    }
    if (Dahua::GenICam::gvspPixelMono8 == nPixelFormat)
    {
        image = QImage(pRgbFrameBuf, nWidth, nHeight, QImage::Format_Grayscale8);
    }
    else
    {
        image = QImage(pRgbFrameBuf,nWidth, nHeight, QImage::Format_RGB888);
    }

    //将QImage的大小收缩或拉伸，与label的大小保持一致。这样label中能显示完整的图片
    QImage imageScale = image.scaled(QSize(ui->label_Pixmap->width(), ui->label_Pixmap->height()));
    QPixmap pixmap = QPixmap::fromImage(imageScale);
    ui->label_Pixmap->setPixmap(pixmap);
    free(pRgbFrameBuf);

    return true;
}

// 窗口关闭响应函数
void MyCammerWidget::closeEvent(QCloseEvent * event)
{
    if (NULL != m_StreamSPtr && m_StreamSPtr->isGrabbing())
    {
        m_StreamSPtr->stopGrabbing();
    }

    if (NULL != m_CameraPtr && m_CameraPtr->isConnected())
    {
        m_CameraPtr->disConnect();
    }
}
