#ifndef FRIENDITEM_H
#define FRIENDITEM_H

#include <QWidget>

namespace Ui {
class frienditem;
}

class frienditem : public QWidget
{
    Q_OBJECT
signals:
    void sig_showChatDialog(int friendId);
public:
    explicit frienditem(QWidget *parent = nullptr);
    ~frienditem();
    //保存成员变量中，设置好友信息
    void setFriendInfo(int friendTd,QString name,QString feeling,int iconId,int status);
    //设置好友为下线状态
    void setFriendOffline();
    const QString &name() const;

private slots:
    void on_pushButton_clicked();

private:
    Ui::frienditem *ui;

    int m_friendTd;
    QString m_name;
    QString m_feeling;
    int m_iconId;
    int m_status;
};

#endif // FRIENDITEM_H
