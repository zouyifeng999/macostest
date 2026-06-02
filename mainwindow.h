#pragma once

#include <QMainWindow>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QListWidget>
#include <QSpinBox>
#include <QProgressBar>

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void onIncrement();
    void onDecrement();
    void onReset();
    void onAddItem();
    void onRemoveItem();
    void onCountChanged(int value);

private:
    void setupUI();
    void setupConnections();

    // Counter section
    QLabel      *m_counterLabel;
    QPushButton *m_btnIncrement;
    QPushButton *m_btnDecrement;
    QPushButton *m_btnReset;
    QProgressBar *m_progressBar;
    int          m_count = 0;

    // List section
    QLineEdit   *m_inputField;
    QPushButton *m_btnAdd;
    QPushButton *m_btnRemove;
    QListWidget *m_listWidget;
};
