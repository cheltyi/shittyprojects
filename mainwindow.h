#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <qlineedit.h>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:

    void on_okButton_clicked();

    void on_selectButton_clicked();

private:
    Ui::MainWindow *ui;
    void changeLineEdit(QColor color, QString text);
};
#endif // MAINWINDOW_H
