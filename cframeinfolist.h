#ifndef CFRAMEINFOLIST_H
#define CFRAMEINFOLIST_H

#define MAXLISTSIZE 10

#include <QDebug>
#include <list>
#include "cFrameInfo.h"

using namespace std;

class CFrameInfolist
{
public:
    CFrameInfolist();
    ~CFrameInfolist();

public:
    int getCFrameInfoListSize();  //获取图片信息列表大小函数
    bool pushBackToCFrameInfoList(const CFrameInfo& frameInfo); //存入图片信息函数
    bool getFromCFrameInfoList(CFrameInfo& frameInfo); //取出图片信息函数
    bool clearCFrameInfoList(); //清空图片信息缓冲列表

private:
    list<CFrameInfo> CFrameInfoList;  //图片信息缓冲列表
};

#endif // CFRAMEINFOLIST_H
