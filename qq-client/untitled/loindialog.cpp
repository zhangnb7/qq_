#include "loindialog.h"
#include "ui_loindialog.h"
#include"QDebug"
#include"QMessageBox"
LoinDialog::LoinDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::LoinDialog)
{
    ui->setupUi(this);
}

LoinDialog::~LoinDialog()
{
    delete ui;
}
//重写父类方法
void LoinDialog::closeEvent(QCloseEvent *event)
{
    //通知kernel,关闭程序
    Q_EMIT sig_clseProcess();
}


void LoinDialog::on_pb_zc_tj_clicked()
{
    //1、从控件上获取用户输入的数据
    QString name=ui->le_zc_nc->text();
    QString tel=ui->le_zc_sj->text();
    QString pass=ui->le_zc_mm->text();
    qDebug()<<"name:"<<name<<",tel:"<<tel<<",pass:"<<pass;
    QString nameTmp=name;
    QString telTmp=tel;
    QString passTmp=pass;

    // 2、校验数据的合法性
    //2.1、校验是否为空或者全空格(移除所有的空格以后判断是否为空)
    if(name.isEmpty()||tel.isEmpty()||pass.isEmpty()||
            nameTmp.remove("").isEmpty()||telTmp.remove("").isEmpty()||
            passTmp.remove("").isEmpty()){
        QMessageBox::about(this,"提示","输入不能空或全是空格");
        return ;
    }

    //2.2、检查长度是否合法(昵称不超过10，电话号码必须是11，密码不超过15)
    if(name.length()>10||tel.length()!=11||pass.length()>15){
        QMessageBox::about(this,"提示","昵称不超过10，电话号码为11位，密码不超过15");
        return ;
    }

    //2.3、内容是否合法(昵称和密码只能是字母、数字、下划线，电话号码必须是全数字)一正则表达式(四阶段学)
    //3、把注册数据发给kernel
    Q_EMIT sig_registerData(name,tel,pass);
}


void LoinDialog::on_pb_zc_qc_clicked()
{
    ui->le_zc_mm->setText("");
    ui->le_zc_nc->setText("");
    ui->le_zc_sj->setText("");
}


void LoinDialog::on_pb_dl_tj_clicked()
{
    //1、从控件上获取用户输入的数据
    QString tel=ui->le_dl_sj->text();
    QString pass=ui->le_dl_mm->text();
    qDebug()<<"tel:"<<tel<<",pass:"<<pass;
    QString telTmp=tel;
    QString passTmp=pass;

    // 2、校验数据的合法性
    //2.1、校验是否为空或者全空格(移除所有的空格以后判断是否为空)
    if(tel.isEmpty()||pass.isEmpty()||
            telTmp.remove("").isEmpty()||
            passTmp.remove("").isEmpty()){
        QMessageBox::about(this,"提示","输入不能空或全是空格");
        return ;
    }

    //2.2、检查长度是否合法(昵称不超过10，电话号码必须是11，密码不超过15)
    if(tel.length()!=11||pass.length()>15){
        QMessageBox::about(this,"提示","昵称不超过10，电话号码为11位，密码不超过15");
        return ;
    }

    //2.3、内容是否合法(昵称和密码只能是字母、数字、下划线，电话号码必须是全数字)一正则表达式(四阶段学)
    //3、把注册数据发给kernel
    Q_EMIT sig_loginData(tel,pass);
}


void LoinDialog::on_pb_dl_qk_clicked()
{
    ui->le_dl_mm->setText("");
    ui->le_dl_sj->setText("");
}

