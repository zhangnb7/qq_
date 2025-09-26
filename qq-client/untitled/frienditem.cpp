#include "frienditem.h"
#include "ui_frienditem.h"
#include"./net02/netmacro02.h"
#include<QBitmap>
frienditem::frienditem(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::frienditem)
{
    ui->setupUi(this);
}

frienditem::~frienditem()
{
    delete ui;
}

void frienditem::setFriendInfo(int friendTd, QString name, QString feeling, int iconId, int status)
{
    // 1、保存到成员变量中
    m_friendTd=friendTd;
    m_name=name;
    m_feeling=feeling;
    m_iconId=iconId;
    m_status=status;
    //2、设置昵称和签名
    ui->lb_nc->setText(m_name);
    ui->lb_zxzt->setText(m_feeling);
    // 3、设置头像
    //拼接头像图片文件的路径
    QString path=QString(":/tx/%1.png").arg(iconId);
    //判断状态是否在线
    if(DEF_STATUS_ONLLNE==m_status){
        // 在线，亮显头像
        ui->pushButton->setIcon(QIcon(path));
    }else{
        //不在线，暗显头像
        QBitmap bp;
        bp.load(path);
        ui->pushButton->setIcon(bp);
    }
}
//设置好友为下线状态
void frienditem::setFriendOffline()
{
    m_status=DEF_STATUS_OFFLLNE;
    QString path=QString(":/tx/%1.png").arg(m_iconId);
    QBitmap bp;
    bp.load(path);
    ui->pushButton->setIcon(bp);

    repaint();
}

void frienditem::on_pushButton_clicked()
{
    Q_EMIT sig_showChatDialog(m_friendTd);
}

const QString &frienditem::name() const
{
    return m_name;
}

