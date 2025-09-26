#ifndef CHARDIALOG_H
#define CHARDIALOG_H

#include <QDialog>

namespace Ui {
class CharDialog;
}

class CharDialog : public QDialog
{
    Q_OBJECT

signals:
    void sig_chatMessage(int friendId,QString content);
public:
    explicit CharDialog(QWidget *parent = nullptr);
    ~CharDialog();

    //保存设置好友昵称和id
    void setFriendIofo(int id,QString name);
    //把聊天内容设置在窗口是
    void setChatMessage(QString content);
    //设置好友不在线
    void setFriendoffline();
private slots:
    void on_pb_fs_clicked();

private:
    Ui::CharDialog *ui;

    int m_id;
    QString m_name;
};

#endif // CHARDIALOG_H
