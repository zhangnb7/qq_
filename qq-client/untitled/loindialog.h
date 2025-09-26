#ifndef LOINDIALOG_H
#define LOINDIALOG_H

#include <QDialog>

QT_BEGIN_NAMESPACE
namespace Ui { class LoinDialog; }
QT_END_NAMESPACE

class LoinDialog : public QDialog
{
    Q_OBJECT
signals:
    //注册数据发送给kernel
    void sig_registerData(QString name, QString tel, QString pass);
    //登录数据发送给kernel
    void sig_loginData(QString tel, QString pass);
    //通知kernel，关闭程序
    void sig_clseProcess();
public:
    LoinDialog(QWidget *parent = nullptr);
    ~LoinDialog();

    //重写父类方法
    void closeEvent(QCloseEvent * event);

private slots:
    void on_pb_zc_tj_clicked();

    void on_pb_zc_qc_clicked();

    void on_pb_dl_tj_clicked();

    void on_pb_dl_qk_clicked();

private:
    Ui::LoinDialog *ui;
};
#endif // LOINDIALOG_H
