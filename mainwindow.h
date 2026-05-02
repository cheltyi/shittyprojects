#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <qlabel.h>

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
    void onNewTriggered();
    void onSaveTriggered();
    void onSaveAsTriggered();
    void onOpenTriggered();
    void onQuitTriggered();
    void changeStatus(const QString &text);

private:
    Ui::MainWindow *ui;
    QString savedFileName;
    QLabel *statusLabel = nullptr;
};
#endif // MAINWINDOW_H
