#include "mainwindow.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QWidget>
#include <QStatusBar>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Qt Demo");
    setMinimumSize(400, 500);
    setupUI();
    setupConnections();
    statusBar()->showMessage("Ready");
}

void MainWindow::setupUI()
{
    auto *central = new QWidget(this);
    setCentralWidget(central);

    auto *mainLayout = new QVBoxLayout(central);
    mainLayout->setSpacing(12);
    mainLayout->setContentsMargins(16, 16, 16, 16);

    // --- Counter group ---
    auto *counterGroup = new QGroupBox("Counter", central);
    auto *counterLayout = new QVBoxLayout(counterGroup);

    m_counterLabel = new QLabel("0", counterGroup);
    m_counterLabel->setAlignment(Qt::AlignCenter);
    m_counterLabel->setStyleSheet("font-size: 48px; font-weight: bold; color: #2c3e50;");

    m_progressBar = new QProgressBar(counterGroup);
    m_progressBar->setRange(0, 10);
    m_progressBar->setValue(0);
    m_progressBar->setTextVisible(false);

    auto *btnLayout = new QHBoxLayout;
    m_btnDecrement = new QPushButton("−", counterGroup);
    m_btnReset     = new QPushButton("Reset", counterGroup);
    m_btnIncrement = new QPushButton("+", counterGroup);

    m_btnDecrement->setFixedHeight(36);
    m_btnReset->setFixedHeight(36);
    m_btnIncrement->setFixedHeight(36);

    m_btnIncrement->setStyleSheet("background-color: #27ae60; color: white; font-size: 18px;");
    m_btnDecrement->setStyleSheet("background-color: #e74c3c; color: white; font-size: 18px;");

    btnLayout->addWidget(m_btnDecrement);
    btnLayout->addWidget(m_btnReset);
    btnLayout->addWidget(m_btnIncrement);

    counterLayout->addWidget(m_counterLabel);
    counterLayout->addWidget(m_progressBar);
    counterLayout->addLayout(btnLayout);

    // --- List group ---
    auto *listGroup = new QGroupBox("Item List", central);
    auto *listLayout = new QVBoxLayout(listGroup);

    auto *inputLayout = new QHBoxLayout;
    m_inputField = new QLineEdit(listGroup);
    m_inputField->setPlaceholderText("Enter item name...");
    m_inputField->setFixedHeight(32);

    m_btnAdd = new QPushButton("Add", listGroup);
    m_btnAdd->setFixedSize(64, 32);
    m_btnAdd->setStyleSheet("background-color: #3498db; color: white;");

    inputLayout->addWidget(m_inputField);
    inputLayout->addWidget(m_btnAdd);

    m_listWidget = new QListWidget(listGroup);
    m_listWidget->setAlternatingRowColors(true);
    m_listWidget->setMinimumHeight(150);

    m_btnRemove = new QPushButton("Remove Selected", listGroup);
    m_btnRemove->setFixedHeight(32);
    m_btnRemove->setStyleSheet("background-color: #e67e22; color: white;");

    listLayout->addLayout(inputLayout);
    listLayout->addWidget(m_listWidget);
    listLayout->addWidget(m_btnRemove);

    mainLayout->addWidget(counterGroup);
    mainLayout->addWidget(listGroup);
    mainLayout->addStretch();
}

void MainWindow::setupConnections()
{
    connect(m_btnIncrement, &QPushButton::clicked, this, &MainWindow::onIncrement);
    connect(m_btnDecrement, &QPushButton::clicked, this, &MainWindow::onDecrement);
    connect(m_btnReset,     &QPushButton::clicked, this, &MainWindow::onReset);
    connect(m_btnAdd,       &QPushButton::clicked, this, &MainWindow::onAddItem);
    connect(m_btnRemove,    &QPushButton::clicked, this, &MainWindow::onRemoveItem);
    connect(m_inputField,   &QLineEdit::returnPressed, this, &MainWindow::onAddItem);
}

void MainWindow::onCountChanged(int value)
{
    m_counterLabel->setText(QString::number(value));
    m_progressBar->setValue(qBound(0, value, 10));
    statusBar()->showMessage(QString("Count: %1").arg(value));
}

void MainWindow::onIncrement()
{
    ++m_count;
    onCountChanged(m_count);
}

void MainWindow::onDecrement()
{
    if (m_count > 0) {
        --m_count;
        onCountChanged(m_count);
    }
}

void MainWindow::onReset()
{
    m_count = 0;
    onCountChanged(m_count);
}

void MainWindow::onAddItem()
{
    const QString text = m_inputField->text().trimmed();
    if (text.isEmpty()) return;

    m_listWidget->addItem(text);
    m_inputField->clear();
    statusBar()->showMessage(QString("Added: %1").arg(text));
}

void MainWindow::onRemoveItem()
{
    auto *item = m_listWidget->currentItem();
    if (!item) {
        QMessageBox::information(this, "No Selection", "Please select an item to remove.");
        return;
    }
    const QString name = item->text();
    delete m_listWidget->takeItem(m_listWidget->row(item));
    statusBar()->showMessage(QString("Removed: %1").arg(name));
}
