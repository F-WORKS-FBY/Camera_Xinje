#include "getframethread.h"


GetFrameThread::GetFrameThread(AcquisitionMode acquisitionMode
                               , IStreamSourcePtr & streamSptr
                               , CFrameInfolist * cFrameInfolist
                               , QObject *parent)
    : QObject(parent)
    , isStop(true)
    , g_AcquisitionMode(acquisitionMode)
    , g_streamSptr(streamSptr)
    , g_cFrameInfolist(cFrameInfolist)
{

}

void GetFrameThread::stop()
{
    QMutexLocker locker(&m_Mutex);
    isStop = true;
}

void GetFrameThread::doWork()
{
    isStop = false;

    while(1)
    {
        if(isStop)
        {
            return;
        }

        CFrame frame;
        CFrameInfo frameInfo;
        //get one frame
        //获取一帧图像
        if (!g_streamSptr)
        {
            isStop = true;
            return;
        }

        bool isSuccess = g_streamSptr->getFrame(frame, 100);
        if (!isSuccess)
        {
            continue;
        }

        // check the frame is valid or not
        // 检查帧数据是否有效
        bool isValid = frame.valid();
        if (!isValid)
        {
            continue;
        }

        //获取帧信息
        bool bet = getCFrameInfo(frame, frameInfo);
        if(!bet)
        {
            continue;
        }

        //将图片信息存入图片信息缓存区
        bool result = storageCFrameInfo(frameInfo);

        if((AcquisitionMode::SingleFrame == g_AcquisitionMode) && result)
        {
            isStop = true;
        }
    }
}

//获取帧信息函数
bool GetFrameThread::getCFrameInfo(const CFrame& frame, CFrameInfo& frameInfo)
{
    CFrameInfo mframeInfo;
    mframeInfo.m_nWidth = frame.getImageWidth();
    mframeInfo.m_nHeight = frame.getImageHeight();
    mframeInfo.m_nBufferSize = frame.getImageSize();
    mframeInfo.m_nPaddingX = frame.getImagePadddingX();
    mframeInfo.m_nPaddingY = frame.getImagePadddingY();
    mframeInfo.m_ePixelType = frame.getImagePixelFormat();
    mframeInfo.m_pImageBuf = (BYTE *)malloc(sizeof(BYTE)* mframeInfo.m_nBufferSize);
    mframeInfo.m_nTimeStamp = frame.getImageTimeStamp();

    /* 内存申请失败，直接返回 */
    if (mframeInfo.m_pImageBuf != NULL)
    {
        memcpy(mframeInfo.m_pImageBuf, frame.getImage(), frame.getImageSize());
        frameInfo = mframeInfo;
        return true;
    }
    return false;
}

//将图片信息存入图片信息缓存区函数
bool GetFrameThread::storageCFrameInfo(const CFrameInfo& frameInfo)
{
    QMutexLocker locker(&m_Mutex);
    bool result = g_cFrameInfolist->pushBackToCFrameInfoList(frameInfo);
    return result;
}
