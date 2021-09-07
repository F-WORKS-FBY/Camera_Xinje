#include "getframethread.h"


GetFrameThread::GetFrameThread(IStreamSourcePtr & streamSptr, QObject *parent)
    : QObject(parent)
    , isStop(true)
    , m_streamSptr(streamSptr)
{
    qRegisterMetaType<CFrameInfo>("CFrameInfo");
}

void GetFrameThread::stop()
{
    QMutexLocker locker(&m_Mutex);
    isStop = true;
}

void GetFrameThread::doWork()
{
    isStop = false;

    CFrame frame;
    CFrameInfo frameInfo;
    while(1)
    {
        QMutexLocker locker(&m_Mutex);
        if(isStop)
        {
            return;
        }

        //get one frame
        //获取一帧图像
        if (!m_streamSptr)
        {
            isStop = true;
            return;
        }

        bool isSuccess = m_streamSptr->getFrame(frame, 100);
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

        emit sendFrame(frameInfo);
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
