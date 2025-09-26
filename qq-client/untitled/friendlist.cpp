#include "friendlist.h"
#include "ui_friendlist.h"

FriendList::FriendList(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::FriendList)
{
    ui->setupUi(this);
    // new一个垂直布局的层的对象
    m_pLayout=new QVBoxLayout;
    //设置小控件之间的间距
    m_pLayout->setSpacing(1);
    //设置小控件和大控件的间距
    m_pLayout->setContentsMargins(0,0,0,0);
    //把层设置到大控件上
    ui->wid_get->setLayout(m_pLayout);

    m_pMenu=new QMenu(this);
    m_pMenu->addAction("添加好友");
    m_pMenu->addAction("系统设置");

            connect(m_pMenu,&QMenu::triggered,
                    this,&FriendList::slot_menuTriggered);
}

FriendList::~FriendList()
{
    if(m_pLayout){
        delete m_pLayout;
        m_pLayout=nullptr;
    }
    delete ui;
}
//设置自己信息
void FriendList::setUserInfo(QString name, QString feeling, int iconId)
{
    ui->lb_nc->setText(name);
    ui->ie_ly->setText(feeling);

    QString path=QString(":/tx/%1.png").arg(iconId);
    ui->pb_tx->setIcon(QIcon(path));
}

void FriendList::addFriend(frienditem *item)
{
    m_pLayout->addWidget(item);
}
//重写父类关闭事件
void FriendList::closeEvent(QCloseEvent *event)
{
    //忽略关闭事件
    event->ignore();
    //弹出，下线询问
    if(QMessageBox::Yes==QMessageBox::question(this,"询问","是否确认关闭?")){
        Q_EMIT sig_offline();
    }
}



void FriendList::on_pb_zxj01_clicked()
{
    QPoint p=QCursor::pos();

    QSize size=m_pMenu->sizeHint();

    QPoint pa=QPoint(p.x(),p.y()-size.height());
    m_pMenu->exec(pa);
}

void FriendList::slot_menuTriggered(QAction *action)
{
    qDebug()<<__func__;

    if(action->text()=="添加好友"){
        Q_EMIT sig_addFriend();
    }else if(action->text()=="系统设置"){
        qDebug()<<"系统设置";
    }
}

