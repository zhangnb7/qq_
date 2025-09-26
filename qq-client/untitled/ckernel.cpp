#include "ckernel.h"
#include "./mediator02/TcpClientMediator02.h"
#include"./net02/netmacro02.h"
#include<QMessageBox>
#include<QInputDialog>
#include"QDebug"
CKernel::CKernel(QObject *parent) : QObject(parent)
{

    setProtocol();
    qDebug()<<"hh2";
    m_pFriendList=new FriendList;
    qDebug()<<"hh1";
    //绑定添加好友信号和槽
    connect(m_pFriendList,&FriendList::sig_addFriend,this,&CKernel::slot_addFriend);
    //绑定下线的信号和槽函数
    connect(m_pFriendList,&FriendList::sig_offline,this,&CKernel::slot_offline);
    qDebug()<<"hh";
    m_pLoginDlg=new LoinDialog;
    m_pLoginDlg->show();
    // 绑定处理注册信息的信号和槽函数
    connect(m_pLoginDlg,&LoinDialog::sig_registerData,this,&CKernel::slot_registerData);
    // 绑定处理登录信息的信号和槽函数
    connect(m_pLoginDlg,&LoinDialog::sig_loginData,this,&CKernel::slot_loginData);
    //绑定退出进程的信号和槽函数
    connect(m_pLoginDlg,&LoinDialog::sig_clseProcess,this,&CKernel::slot_closeProcess);
    //new一个终结者对象
    m_pMediator=new TcpClientMediator02;
    //打开网络
    if(!m_pMediator->initNet()){
        QMessageBox::about(m_pLoginDlg,"标题","打开失败");
        exit(1);
    }
    //连接处理所有数据的信号和槽函数
    QObject::connect(m_pMediator,&TcpClientMediator02::sid_transmitData,this,&CKernel::slot_transmitData);
}

CKernel::~CKernel()
{

    if(m_pLoginDlg){
        m_pLoginDlg->hide();
        delete m_pLoginDlg;
        m_pLoginDlg=nullptr;
    }
    if(m_pMediator){
        m_pMediator->iniunInitNet();
        delete m_pMediator;
        m_pMediator=nullptr;
    }
    if(m_pFriendList){
        m_pFriendList->hide();
        delete m_pFriendList;
        m_pFriendList=nullptr;
    }
}

QString CKernel::gb2312ToUtf8(char *src)
{
    QTextCodec* dc=QTextCodec::codecForName("gb2312");
    return dc->toUnicode(src);
}

void CKernel::utf8ToGb2312(QString src, char *dst, int len)
{
    QTextCodec* dc=QTextCodec::codecForName("gb2312");
    QByteArray ba=dc->fromUnicode(src);
    strcpy_s(dst,len,ba.data());
}

void CKernel::setProtocol()
{
    qDebug() << __func__ ;
    //数组初始化0
    memset(m_vecProtocol, 0, sizeof(m_vecProtocol));
    //绑定协议头和处理函数
    m_vecProtocol[DEF_PROTOCOL_REGISTER_RS  - DEF_PROTOCOL_BASE - 1] = &CKernel::dealRegisterRq;
    m_vecProtocol[DEF_PROTOCOL_LOGIN_RS     - DEF_PROTOCOL_BASE - 1] = &CKernel::dealLoginRq;
    m_vecProtocol[DEF_PROTOCOL_FRIEND_INFO  - DEF_PROTOCOL_BASE - 1] = &CKernel::dealFriendInfo;
    m_vecProtocol[DEF_PROTOCOL_CHAT_RQ      - DEF_PROTOCOL_BASE - 1] = &CKernel::dealChatRq;
    m_vecProtocol[DEF_PROTOCOL_CHAT_RS      - DEF_PROTOCOL_BASE - 1] = &CKernel::dealChatRs;
    m_vecProtocol[DEF_PROTOCOL_OFFLINE_RQ   - DEF_PROTOCOL_BASE - 1] = &CKernel::dealOfflineRq;
    m_vecProtocol[DEF_PROTOCOL_ADD_FREND_RQ   - DEF_PROTOCOL_BASE - 1] = &CKernel::dealAddFriendRq;
    m_vecProtocol[DEF_PROTOCOL_ADD_FREND_RS   - DEF_PROTOCOL_BASE - 1] = &CKernel::dealAddFriendRs;
}
//处理注册请求
void CKernel::dealRegisterRq(char* data, int len, unsigned long from) {
    qDebug()<< __func__;
    //拆
    STRU_REGISTER_RS* rs=(STRU_REGISTER_RS*)data;
    switch(rs->result){
    case DEF_REGISTER_SUCCESS:
        QMessageBox::about(m_pLoginDlg,"提示","注册成功");
        break;
    case DEF_REGISTER_TEL_EXISTS:
        QMessageBox::about(m_pLoginDlg,"提示","注册失败，电话号码已被注册");
        break;
    case DEF_REGISTER_NAME_EXISTS:
        QMessageBox::about(m_pLoginDlg,"提示","注册失败，昵称码已被注册");
        break;
    default:
        break;

    }

    qDebug()<<"result:"<<rs->result;

}
//处理登录请求
void CKernel::dealLoginRq(char* data, int len, unsigned long from) {
qDebug()<<__func__;

//拆
STRU_LOGIN_RS* rs=(STRU_LOGIN_RS*)data;
switch(rs->result){
case DEF_LOGIN_SUCCESS:
{
    //保存当前用户id
    m_id=rs->userId;
    //
    m_pLoginDlg->hide();
    m_pFriendList->show();
}
    break;
case DEF_LOGIN_PASSWORD_EXISTS:
    QMessageBox::about(m_pLoginDlg,"提示","登录失败，密码错误");
    break;
case DEF_LOGIN_TEL_NOT_EXISTS:
    QMessageBox::about(m_pLoginDlg,"提示","注册失败，手机好未被注册");
    break;
default:
    break;

}

}
//处理好友请求
void CKernel::dealFriendInfo(char *data, int len, unsigned long from)
{
    qDebug()<<__func__;
    STRU_FRIEND_INFO* info=(STRU_FRIEND_INFO*)data;

    QString name=gb2312ToUtf8(info->name);
    QString feeling=gb2312ToUtf8(info->feeling);
    // 2、判断是不是自己的信息
    if(m_id==info->id){
        //保存自己信息
        m_name=name;
        // 把自己的信息设置到用户界面上
        m_pFriendList->setUserInfo(name,feeling,info->iconId);
        return;
    }
    //是好友的信息，判断是否已经添加到列表上了
    if(m_mapIdToFriendItem.count(info->id)>0){
        //如果已经在列表上//取出好友的对象
        frienditem* item=m_mapIdToFriendItem[info->id];
        // 更新好友的信息
        item->setFriendInfo(info->id,name,feeling,info->iconId,info->status);
    }else{
        // 没有在列表上
        // new一个好友对象
        frienditem* item=new frienditem;
        //设置好友的信息
        item->setFriendInfo(info->id,name,feeling,info->iconId,info->status);
        //把好友添加到列表上
        m_pFriendList->addFriend(item);
        //保存好友的对象friendItem
        m_mapIdToFriendItem[info->id]=item;
        //绑定显示聊天窗口的信号和槽函数
        connect(item,&frienditem::sig_showChatDialog,this,&CKernel::slot_showChatDialog);
        //new 一个好友窗口
        CharDialog* chat=new CharDialog;
        //设置聊天窗口属性
        chat->setFriendIofo(info->id,name);
        //把聊天窗口保存到map中
        m_mapIdToChatdlg[info->id]=chat;

        connect(chat,&CharDialog::sig_chatMessage,
               this,&CKernel::slot_chatMessage);
    }
}
//处理聊天请求
void CKernel::dealChatRq(char *data, int len, unsigned long from)
{
    qDebug()<<__func__;

    STRU_CHAT_RQ* rq=(STRU_CHAT_RQ*)data;

    if(m_mapIdToChatdlg.count(rq->userID)>0){
        CharDialog* chat=m_mapIdToChatdlg[rq->userID];

        chat->setChatMessage(rq->content);

        chat->show();
    }
}
 //处理聊天回复
void CKernel::dealChatRs(char *data, int len, unsigned long from)
{
    qDebug()<<__func__;

    STRU_CHAT_RS* rs=(STRU_CHAT_RS*)data;

    if(m_mapIdToChatdlg.count(rs->friendId)>0){
        CharDialog* chat=m_mapIdToChatdlg[rs->friendId];

        chat->setFriendoffline();

        chat->show();
    }
}
//处理下线请求
void CKernel::dealOfflineRq(char *data, int len, unsigned long from)
{
    qDebug()<<__func__;

    STRU_OFFLINE_RQ* rq=(STRU_OFFLINE_RQ*)data;

    if(m_mapIdToFriendItem.count(rq->userId)>0){
        frienditem* item=m_mapIdToFriendItem[rq->userId];
        item->setFriendOffline();
    }
}
//处理添加好友请求
void CKernel::dealAddFriendRq(char *data, int len, unsigned long from)
{
    qDebug()<<__func__;

    STRU_ADD_FREND_RQ* rq=(STRU_ADD_FREND_RQ*)data;

    STRU_ADD_FREND_RS rs;
    rs.userid=rq->userid;
    rs.frendid=m_id;
    strcpy_s(rs.userName,sizeof(rs.userName),rq->userName);
    strcpy_s(rs.frendName,sizeof(rs.frendName),rq->frendName);
    if(QMessageBox::Yes == QMessageBox::question(m_pFriendList,
   "添加好友",QString("[%1]想要添加为你的好友").arg(rq->userName))){
        rs.result=DEF_ADD_FREND_SUCCESS;
    }else{
        rs.result=DEF_ADD_FREND_REFUSE;
    }
        m_pMediator->sendData((char*)&rs,sizeof(rs),67);
}
//处理添加好友回复
void CKernel::dealAddFriendRs(char *data, int len, unsigned long from)
{
    qDebug()<<__func__;

    STRU_ADD_FREND_RS* rs=(STRU_ADD_FREND_RS*)data;
    QString friendName=gb2312ToUtf8(rs->frendName);
    switch(rs->result){
    case DEF_ADD_FREND_SUCCESS:
        QMessageBox::about(m_pFriendList,"提示",QString("添加【%1】成功").arg(friendName));
        break;
    case DEF_ADD_FREND_OFFLINE:
        QMessageBox::about(m_pFriendList,"提示",QString("添加【%1】失败，对方不在线").arg(friendName));
        break;
    case DEF_ADD_FREND_REFUSE:
        QMessageBox::about(m_pFriendList,"提示",QString("添加【%1】失败，对方拒绝").arg(friendName));
        break;
    case DEF_ADD_FREND_NOT_EXISTS:
        QMessageBox::about(m_pFriendList,"提示",QString("添加【%1】失败，对方不存在").arg(friendName));
        break;
    default:
        break;
    }
}
 //处理所有接收到的数据
void CKernel::slot_transmitData(char *data, int len, unsigned long from)
{

        qDebug()<<__func__;
        //取出协议头
        PackType type = *(PackType*)data;

        //根据协议头计算出数组下标
        int index = type - DEF_PROTOCOL_BASE - 1;

        //判断数组在有效范围内
        if (index >= 0 && index < DEF_PROTOCOL_COUNT) {
            PFUN pf = m_vecProtocol[index];
            if (pf != nullptr) {
                (this->*pf)(data, len, from);
            }
            else {
                //说明:1、协议头没绑定;2、结构体定义的时候协头赋值错误
                qDebug() << "type2" << type;
            }
        }
        else {
            //说明:1、type不是在结构体最开头声明的;2、发送和接收函数有问题
            qDebug()<< "type1" << type;
        }
        delete[] data;

}
//处理注册数据，发送给服务端
void CKernel::slot_registerData(QString name, QString tel, QString pass)
{
    qDebug()<<__func__;

    //打包
    STRU_REGISTER_RQ rq;
//    strcpy_s(rq.name,   sizeof(rq.name),    name.toStdString().c_str());
    utf8ToGb2312(name,rq.name,sizeof(rq.name));
    strcpy_s(rq.pass,   sizeof(rq.pass),    pass.toStdString().c_str());
    strcpy_s(rq.tel,    sizeof(rq.tel),     tel.toStdString().c_str());
    //发送给服务端
    m_pMediator->sendData((char*)&rq,sizeof(rq),23);
}
//处理登录数据，发送给服务端
void CKernel::slot_loginData( QString tel, QString pass)
{
    qDebug()<<__func__;

    //打包
    STRU_LOGIN_RQ rq;
    strcpy_s(rq.pass,   sizeof(rq.pass),    pass.toStdString().c_str());
    strcpy_s(rq.tel,    sizeof(rq.tel),     tel.toStdString().c_str());
    //发送给服务端
    m_pMediator->sendData((char*)&rq,sizeof(rq),23);
}
 //处理显示好友聊天窗口
void CKernel::slot_showChatDialog(int frienId)
{
    qDebug()<<__func__;
    if(m_mapIdToChatdlg.count(frienId)>0){
        CharDialog* chat=m_mapIdToChatdlg[frienId];
        chat->show();
    }
}
//处理聊天内容
void CKernel::slot_chatMessage(int frendId, QString content)
{
    qDebug()<<__func__;
    //打包
    STRU_CHAT_RQ rq;
    rq.userID=m_id;
    rq.frendID=frendId;
    strcpy_s(rq.content,sizeof(rq.content),content.toStdString().c_str());
    //发送给服务端
    m_pMediator->sendData((char*)&rq,sizeof(rq),23);
}
//处理关闭程序的信号
void CKernel::slot_closeProcess()
{
    qDebug()<<__func__;

    if(m_pLoginDlg){
        m_pLoginDlg->hide();
        delete  m_pLoginDlg;
        m_pLoginDlg = nullptr;
    }
    if(m_pFriendList){
        m_pFriendList->hide();
        delete  m_pFriendList;
        m_pFriendList = nullptr;
    }
    if(m_pMediator){
        m_pMediator->iniunInitNet();
        delete  m_pMediator;
        m_pMediator = nullptr;
    }
    for(auto ite=m_mapIdToChatdlg.begin();ite != m_mapIdToChatdlg.end();){
        //取出节点的窗口对象
        CharDialog* chat=ite.value();
        //窗口回收
        if(chat){
            chat->hide();
            delete chat;
            chat=nullptr;
        }
        //把无效节点移除
        ite=m_mapIdToChatdlg.erase(ite);

    }
    exit(0);
}
//处理下线信号
void CKernel::slot_offline()
{
    qDebug()<<__func__;
    STRU_OFFLINE_RQ rq;
    rq.userId=m_id;
    m_pMediator->sendData((char*)&rq,sizeof(rq),67);

    slot_closeProcess();
}
//处理添加好友信号
void CKernel::slot_addFriend()
{
    qDebug()<<__func__;

    //弹出一个窗口输入好友名
    QString name=QInputDialog::getText(m_pFriendList,"添加好友","请输入昵称:");
    QString nameTmp=name;

    //判断空格
    if(name.isEmpty()||nameTmp.remove(" ").isEmpty()){
        QMessageBox::about(m_pFriendList,"提示","请输入正确好友信息");
        return;
    }
    //判断是否是自己的昵称
    if(m_name==name){
        QMessageBox::about(m_pFriendList,"提示","不能添加自己为好友");
        return;

    }
    //判断是否已经为好友了
    for(auto ite=m_mapIdToFriendItem.begin();ite != m_mapIdToFriendItem.end();ite++){
        //取出好友的friendTtem
        frienditem* item=ite.value();
        //判断好友昵称输入和自己昵称是否相同
        if(name==item->name()){
            QMessageBox::about(m_pFriendList,"提示","已经是好友，不需要重复添加");
            return ;
        }
    }
    //给服务端发送添加好友请求
    STRU_ADD_FREND_RQ rq;
    rq.userid=m_id;
    strcpy_s(rq.userName,sizeof(rq.userName),m_name.toStdString().c_str());
    utf8ToGb2312(name,rq.frendName,sizeof(rq.frendName));
    qDebug()<<__func__;
    m_pMediator->sendData((char*)&rq,sizeof(rq),2);
    qDebug()<<__func__;
}



