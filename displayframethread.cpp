#include "displayframethread.h"

DisplayFrameThread::DisplayFrameThread(AcquisitionMode acquisitionMode, CFrameInfolist * cFrameInfolist,  QObject *parent)
    : QObject(parent)
    , isStop(true)
    , d_AcquisitionMode(acquisitionMode)
    , d_cFrameInfolist(cFrameInfolist)
    , currentFPS(DEFAULT_FPS)
    , current_Time(0)
    , last_Time(0)
    , diff_Time(0)
{
    //注册自定义数据类型
    qRegisterMetaType<uint64_t>("uint64_t");
}

void DisplayFrameThread::stop()
{
    QMutexLocker locker(&m_Mutex);
    isStop = true;
}

void DisplayFrameThread::doWork()
{
    isStop = false;
    int DisplayFrameThread = 0;

    while(1)
    {
        Sleep(10);

        if(isStop)
        {
            return;
        }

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

        if(AcquisitionMode::SingleFrame == d_AcquisitionMode)
        {
            isStop = true;
        }


qDebug() << "DisplayFrameThread : " << QString::number(++DisplayFrameThread);
    }
}

//显示控制函数
bool DisplayFrameThread::displayControl(CFrameInfo& frameInfo)
{
    QMutexLocker locker(&m_Mutex);

    //若采集模式为单次采集则必定显示
    if(AcquisitionMode::SingleFrame == d_AcquisitionMode)
    {
        bool bet = d_cFrameInfolist->getFromCFrameInfoList(frameInfo);
        return bet;
    }
    else if(AcquisitionMode::Continuous == d_AcquisitionMode)
    {
        //若缓冲列表数小于5则不显示
        if (d_cFrameInfolist->getCFrameInfoListSize() < 5)
        {
//qDebug() << "d_cFrameInfolist->getCFrameInfoListSize() < 5: " << QString::number(d_cFrameInfolist->getCFrameInfoListSize());
            return false;
        }
//qDebug() << "d_cFrameInfolist->getCFrameInfoListSize() > 5: " << QString::number(d_cFrameInfolist->getCFrameInfoListSize());
        d_cFrameInfolist->getFromCFrameInfoList(frameInfo);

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

//帧率设置函数
void DisplayFrameThread::DisplayFPSSet(int fps)
{
qDebug() << "-------------------------------------------DisplayFrameThread::DisplayFPSSet";
    currentFPS = fps;
}

