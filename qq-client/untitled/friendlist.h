#ifndef FRIENDLIST_H
#define FRIENDLIST_H

#include <QDialog>
#include<QDebug>
#include<QCloseEvent>
#include<QMessageBox>
#include<QVBoxLayout>
#include<QMenu>
#include"frienditem.h"
namespace Ui {
class FriendList;
}

class FriendList : public QDialog
{
    Q_OBJECT
signals:
    //通知kernel,下线s
    void sig_offline();

    void sig_addFriend();
public:
    explicit FriendList(QWidget *parent = nullptr);
    ~FriendList();
    //设置自己信息
    void setUserInfo(QString name,QString feeling,int iconId);
    //添加好友列表
    void addFriend(frienditem* item);
    //重写父类关闭事件
    void closeEvent(QCloseEvent* event);


private slots:
    void on_pb_zxj01_clicked();

    void slot_menuTriggered(QAction *action);
private:
    Ui::FriendList *ui;

    //定义一个垂直布局
    QVBoxLayout* m_pLayout;
    //定义一个菜单
    QMenu* m_pMenu;
};

#endif // FRIENDLIST_H
