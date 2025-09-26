#include "chardialog.h"
#include "ui_chardialog.h"
#include<QTime>
CharDialog::CharDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::CharDialog)
{
    ui->setupUi(this);


}

CharDialog::~CharDialog()
{
    delete ui;
}
//保存设置好友昵称和id
void CharDialog::setFriendIofo(int id, QString name)
{
    m_id=id;
    m_name=name;

    setWindowTitle(QString("与【%1】的聊天窗口").arg(m_name));
}
//把聊天内容设置在窗口是
void CharDialog::setChatMessage(QString content)
{
    ui->tb_lt_ck->append(QString("[%1] %2").arg(m_name).arg(QTime::currentTime().toString("hh:mm:ss")));
    ui->tb_lt_ck->append(content);
}
//设置好友不在线
void CharDialog::setFriendoffline()
{
    ui->tb_lt_ck->append(QString("[%1] %2不在线").arg(m_name).arg(QTime::currentTime().toString("hh:mm:ss")));
}
//点击发送按钮
void CharDialog::on_pb_fs_clicked()
{
    //获取用户输入内容
    QString content=ui->te_lt_sr_ck->toPlainText();
    //校验内容
    if(content.isEmpty()||content.remove(" ").isEmpty()){
        ui->te_lt_sr_ck->setText("");
        return;
    }
    //获取用户输入内容（格式
    content =ui->te_lt_sr_ck->toHtml();
    //把内容显示到窗口上
    ui->tb_lt_ck->append(QString("[我] %1").arg(QTime::currentTime().toString("hh:mm:ss")));
    ui->tb_lt_ck->append(content);
    //清空下面的窗口
    ui->te_lt_sr_ck->setText("");
    //把聊天记录发给kerel
    Q_EMIT sig_chatMessage(m_id,content);
}

