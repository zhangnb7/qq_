#ifndef CKERNEL_H
#define CKERNEL_H

#include <QObject>
#include<QTextCodec>
#include<QMap>
#include <loindialog.h>
#include<chardialog.h>
#include<friendlist.h>
#include<frienditem.h>
#include"./mediator02/INetMediator02.h"
class CKernel;
typedef void (CKernel::* PFUN)(char* data, int len, unsigned long from);
class CKernel : public QObject
{
    Q_OBJECT
public:
    explicit CKernel(QObject *parent = nullptr);
    ~CKernel();

    //转码
    QString gb2312ToUtf8(char* src);

    void utf8ToGb2312(QString src,char* dst,int len);
    //绑定协议头和处理函数（往函数地址组里面存值）
    void setProtocol();
//    处理注册请求
    void dealRegisterRq(char* data, int len, unsigned long from);
//    处理登录请求
    void dealLoginRq(char* data, int len, unsigned long from);
    //处理好友请求
    void dealFriendInfo(char* data, int len, unsigned long from );
    //处理聊天请求
    void dealChatRq(char* data, int len, unsigned long from);
    //处理聊天回复
    void dealChatRs(char* data, int len, unsigned long from);
    //处理下线请求
    void dealOfflineRq(char* data, int len, unsigned long from);
    //处理添加好友请求
    void dealAddFriendRq(char* data, int len, unsigned long from);
    //处理添加好友回复
    void dealAddFriendRs(char* data, int len, unsigned long from);
signals:

public slots:
    //处理所有接收到的数据
    void slot_transmitData(char* data,int len,unsigned long from);

    //处理注册数据，发送给服务端
    void slot_registerData(QString name,QString tel,QString pass);
    //处理登录数据，发送给服务端
    void slot_loginData(QString tel,QString pass);

    //处理显示好友聊天窗口
    void slot_showChatDialog(int frienId);
    //处理聊天内容
    void slot_chatMessage(int frendId,QString content);
    //处理关闭程序的信号
    void slot_closeProcess();
    //处理下线信号
    void slot_offline();
    //处理添加好友信号
    void slot_addFriend();
private:
    int m_id;
    LoinDialog* m_pLoginDlg;
    InetMedilator02* m_pMediator;
    FriendList* m_pFriendList;
    QString m_name;
    PFUN m_vecProtocol[10];

    QMap<int,frienditem*> m_mapIdToFriendItem;

    QMap<int,CharDialog*> m_mapIdToChatdlg;
};

#endif // CKERNEL_H
