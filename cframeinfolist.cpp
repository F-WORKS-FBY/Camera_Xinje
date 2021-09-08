#include "cframeinfolist.h"

CFrameInfolist::CFrameInfolist()
{

}

CFrameInfolist::~CFrameInfolist()
{
    //清空图片信息列表
    CFrameInfoList.clear();
}

//获取图片信息列表大小函数
int CFrameInfolist::getCFrameInfoListSize()
{
    return CFrameInfoList.size();
}

//存入图片信息函数
bool CFrameInfolist::pushBackToCFrameInfoList(const CFrameInfo& frameInfo)
{
    int lastSize = CFrameInfoList.size();
    CFrameInfoList.push_back(frameInfo);
    int currentSize = CFrameInfoList.size();
    bool result = false;

    //插入成功则结果为true
    if(lastSize < currentSize)
    {
        result = true;
    }

    //队列大小大于MAXLISTSIZE则挤出开头项
    if (CFrameInfoList.size() > MAXLISTSIZE)
    {
        CFrameInfoList.pop_front();
    }

    return result;
}

//取出图片信息函数
bool CFrameInfolist::getFromCFrameInfoList(CFrameInfo& frameInfo)
{

    if(CFrameInfoList.size() == 0)
    {
        return false;
    }

    frameInfo = CFrameInfoList.front();
    CFrameInfoList.pop_front();

    return true;
}

//清空图片信息缓冲列表
bool CFrameInfolist::clearCFrameInfoList()
{
    CFrameInfoList.clear();
    if(0 == CFrameInfoList.size())
    {
        return true;
    }

    return false;
}
