#ifndef FORM_H
#define FORM_H

#include <QWidget>
#include "GenICam/System.h"
#include <QFrame>
#include <QResizeEvent>

using namespace Dahua::GenICam;

namespace Ui {
class Form;
}

class Form : public QWidget
{
    Q_OBJECT

public:
    explicit Form(QWidget *parent = 0);
    ~Form();

private:
    /* 枚举系统状态 */
    enum ESystemStatusType
    {
        findSystemObjSuccess = 0,	//寻找设备成功
        findSystemObjFail = 1,	    //寻找设备失败
        ConnectStatus = 2,          //设备连接状态
        DisConnectStatus = 3,       //设备断开状态
        StartStatus = 4,            //设备启动状态
        StopStatus  = 5,            //设备停止状态
    };

    void initUi();
    void findSystemObj();
    void widgetControl(ESystemStatusType SystemStatusType);
    void comboBoxEAcquisitionModeSet(int nIndex);

private slots:
    void on_comboBoxCameraKey_currentIndexChanged(int nIndex);
    void on_comboBoxFPS_currentIndexChanged();
    void on_pushButtonRefresh_clicked();
    void on_pushButtonConnectDisconnect_clicked();
    void on_pushButtonStartStop_clicked();
    void closeEvent(QCloseEvent * event);

private:
    Ui::Form *ui;

    Dahua::Infra::TVector<Dahua::GenICam::ICameraPtr> m_vCameraPtrList;	// 发现的相机列表
};

#endif // FORM_H

