#pragma once

#include <string.h>
//定义加载的版本号
#define DEF_VERSION_HIGH  (2)
#define DEF_VERSION_LOW  (2)

//UDP的端口号
#define DEF_UDP_PORT (12345)

//TCP的端口号
#define DEF_TCP_PORT (12346)

//TCP服务端的ip地址
#define DEF_TCP_SERVER_IP   ("192.168.96.243")

//TCP监听队列的长度
#define DEF_LISTEN_QUEUE_LENGTH (100)

//昵称，手机号，密码长度
#define _DEF_MAX_LEGTH						(100)
//信息长度
#define _DEF_CONTENT_LEGTH					(4096)
//协议头个数
#define DEF_PROTOCOL_COUNT					(10)
//注册结果
#define DEF_REGISTER_SUCCESS				(0)
#define DEF_REGISTER_NAME_EXISTS			(1)
#define DEF_REGISTER_TEL_EXISTS				(2)

//登录结果
#define DEF_LOGIN_SUCCESS					(0)
#define DEF_LOGIN_PASSWORD_EXISTS			(1)
#define DEF_LOGIN_TEL_NOT_EXISTS			(2)
//消息结果
#define DEF_send_success					(0)
#define DEF_send_fail						(1)
//添加好友结果
#define DEF_ADD_FREND_SUCCESS				(0)
#define DEF_ADD_FREND_REFUSE				(1)
#define DEF_ADD_FREND_NOT_EXISTS			(2)
#define DEF_ADD_FREND_OFFLINE				(3)
//用户状态
#define DEF_STATUS_ONLLNE					(0)
#define DEF_STATUS_OFFLLNE					(1)
//协议头(双端协商好的，放在结构体的开头，用来分辨这个结构体是哪个结构体的值)
#define DEF_PROTOCOL_BASE					(1000)

#define DEF_PROTOCOL_REGISTER_RQ					(DEF_PROTOCOL_BASE+1)
#define DEF_PROTOCOL_REGISTER_RS					(DEF_PROTOCOL_BASE+2)
#define DEF_PROTOCOL_LOGIN_RQ						(DEF_PROTOCOL_BASE+3)
#define DEF_PROTOCOL_LOGIN_RS						(DEF_PROTOCOL_BASE+4)
#define DEF_PROTOCOL_CHAT_RQ						(DEF_PROTOCOL_BASE+5)
#define DEF_PROTOCOL_CHAT_RS						(DEF_PROTOCOL_BASE+6)
#define DEF_PROTOCOL_ADD_FREND_RQ					(DEF_PROTOCOL_BASE+7)
#define DEF_PROTOCOL_ADD_FREND_RS					(DEF_PROTOCOL_BASE+8)
#define DEF_PROTOCOL_OFFLINE_RQ						(DEF_PROTOCOL_BASE+9)
#define DEF_PROTOCOL_FRIEND_INFO					(DEF_PROTOCOL_BASE+10)

typedef int PackType;
//请求结构体

//注册请求：昵称，手机号，密码
typedef struct STRU_REGISTER_RQ {
    STRU_REGISTER_RQ():type(DEF_PROTOCOL_REGISTER_RQ){
        memset(name, 0, _DEF_MAX_LEGTH);
        memset(tel, 0, _DEF_MAX_LEGTH);
        memset(pass, 0, _DEF_MAX_LEGTH);
    }
    PackType type;
    char name[_DEF_MAX_LEGTH];
    char tel[_DEF_MAX_LEGTH];
    char pass[_DEF_MAX_LEGTH];
}STRU_REGISTER_RQ;
//注册回复：注册成功，失败：昵称被注册or电话被注册
typedef struct STRU_REGISTER_RS {
    STRU_REGISTER_RS():type(DEF_PROTOCOL_REGISTER_RS), result(DEF_REGISTER_TEL_EXISTS)
    {}
    PackType type;
    int result;

}STRU_REGISTER_RS;

//登录请求：手机号，密码
typedef struct STRU_LOGIN_RQ {
    STRU_LOGIN_RQ():type(DEF_PROTOCOL_LOGIN_RQ){
        memset(tel, 0, _DEF_MAX_LEGTH);
        memset(pass, 0, _DEF_MAX_LEGTH);
    }
    PackType type;
    char tel[_DEF_MAX_LEGTH];
    char pass[_DEF_MAX_LEGTH];
}STRU_LOGIN_RQ;
//登录回复：登录成功，失败：昵称被注册or电话未注册
typedef struct STRU_LOGIN_RS {
    STRU_LOGIN_RS():type(DEF_PROTOCOL_LOGIN_RS),result(DEF_LOGIN_TEL_NOT_EXISTS),userId(0)
    {}
    PackType type;
    int userId;
    int result;
}STRU_LOGIN_RS;

//聊天请求：自己id，好友id，聊天内容
typedef struct STRU_CHAT_RQ {
    STRU_CHAT_RQ() :type(DEF_PROTOCOL_CHAT_RQ),userID(0), frendID(0) {
        memset(content, 0, _DEF_CONTENT_LEGTH);
    }
    PackType type;
    int userID;
    int frendID;
    char content[_DEF_CONTENT_LEGTH];
}STRU_CHAT_RQ;
//聊天回复：发送结果（如果不在线就发送失败，
typedef struct STRU_CHAT_RS {
    STRU_CHAT_RS() :type(DEF_PROTOCOL_CHAT_RS),result(DEF_send_fail),friendId(0)
    {}
    PackType type;
    int friendId;
    int result;
}STRU_CHAT_RS;

//添加好友请求：好友昵称，用户id，用户昵称
typedef struct STRU_ADD_FREND_RQ{
    STRU_ADD_FREND_RQ() :type(DEF_PROTOCOL_ADD_FREND_RQ),userid(0){
        memset(userName, 0, _DEF_MAX_LEGTH);
        memset(frendName, 0, _DEF_MAX_LEGTH);
    }
    PackType type;
    int userid;
    char userName[_DEF_MAX_LEGTH];
    char frendName[_DEF_MAX_LEGTH];
}STRU_ADD_FREND_RQ;
//添加好友回复：结果成功：（拒绝添加好友，用户不存在，用户不在线），用户id，好友id，好友昵称
typedef struct STRU_ADD_FREND_RS{
    STRU_ADD_FREND_RS() :type(DEF_PROTOCOL_ADD_FREND_RS),result(0), userid(0), frendid(0){
        memset(frendName, 0, _DEF_MAX_LEGTH);
        memset(userName,0,_DEF_MAX_LEGTH);
    }
    PackType type;
    int result;
    int userid;
    int frendid;
    char frendName[_DEF_MAX_LEGTH];
    char userName[_DEF_MAX_LEGTH];
}STRU_ADD_FREND_RS;

//下线请求：用户id
typedef struct STRU_OFFLINE_RQ{
    STRU_OFFLINE_RQ():type(DEF_PROTOCOL_OFFLINE_RQ),userId(0){}
    PackType type;
    int userId;
}STRU_OFFLINE_RQ;

//好友信息：好友id，昵称，头像id，签名，状态
typedef struct STRU_FRIEND_INFO {
    STRU_FRIEND_INFO() :type(DEF_PROTOCOL_FRIEND_INFO),id(0), iconId(0), status(DEF_STATUS_OFFLLNE){
        memset(name, 0, _DEF_MAX_LEGTH);
        memset(feeling, 0, _DEF_MAX_LEGTH);
    }
    PackType type;
    int id;
    int iconId;
    int status;
    char name[_DEF_MAX_LEGTH];
    char feeling[_DEF_MAX_LEGTH];
}STRU_FRIEND_INFO;
