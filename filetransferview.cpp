#include "FileTransferView.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFileDialog>

FileTransferView::FileTransferView(QWidget* parent)
    : QWidget(parent)
{
    setWindowTitle("文件一键传输");

    QLabel* sourceLabel = new QLabel("源文件夹:");
    sourceEntry = new QLineEdit();
    QPushButton* sourceButton = new QPushButton("浏览文件夹");

    QLabel* destinationLabel = new QLabel("目标文件夹:");
    destinationEntry = new QLineEdit();
    QPushButton* destinationButton = new QPushButton("浏览文件夹");

    QLabel* intervalLabel = new QLabel("自动传输间隔(秒): ");
    intervalEntry = new QDoubleSpinBox();
    intervalEntry->setMinimumSize(100, 30);
    intervalEntry->setMaximum(std::numeric_limits<double>::max());

    QPushButton* changeButton = new QPushButton("更改");
    toggleButton = new QPushButton("自动传输");
    transferButton = new QPushButton("移动文件");

    connect(sourceButton, &QPushButton::clicked, this, [this]() {
        QString folder = QFileDialog::getExistingDirectory(this, tr("选择文件夹"));
        if (!folder.isEmpty()) {
            sourceEntry->setText(folder);
            emit sourceFolderSelected(folder);
        }
    });

    connect(destinationButton, &QPushButton::clicked, this, [this]() {
        QString folder = QFileDialog::getExistingDirectory(this, tr("选择文件夹"));
        if (!folder.isEmpty()) {
            destinationEntry->setText(folder);
            emit destinationFolderSelected(folder);
        }
    });

    connect(changeButton, &QPushButton::clicked, this, [this]() {
        emit transferIntervalChanged(intervalEntry->value());
    });

    connect(toggleButton, &QPushButton::clicked, this, [this]() {
        emit toggleAutoTransferClicked(sourceEntry->text(), destinationEntry->text(), intervalEntry->value());
    });

    connect(transferButton, &QPushButton::clicked, this, [this]() {
        emit manualTransferClicked(sourceEntry->text(), destinationEntry->text());
    });

    QVBoxLayout* mainLayout = new QVBoxLayout;
    QHBoxLayout* sourceLayout = new QHBoxLayout;
    sourceLayout->addWidget(sourceLabel);
    sourceLayout->addWidget(sourceEntry);
    sourceLayout->addWidget(sourceButton);
    mainLayout->addLayout(sourceLayout);

    QHBoxLayout* destinationLayout = new QHBoxLayout;
    destinationLayout->addWidget(destinationLabel);
    destinationLayout->addWidget(destinationEntry);
    destinationLayout->addWidget(destinationButton);
    mainLayout->addLayout(destinationLayout);

    QHBoxLayout* intervalLayout = new QHBoxLayout;
    intervalLayout->addWidget(intervalLabel);
    intervalLayout->addWidget(intervalEntry);
    intervalLayout->addWidget(changeButton);
    intervalLayout->addWidget(toggleButton);
    mainLayout->addLayout(intervalLayout);

    mainLayout->addWidget(transferButton);
    setLayout(mainLayout);
}

void FileTransferView::setAutoTransferStatus(bool enabled) {
    if (enabled) {
        toggleButton->setText("停止自动传输");
        toggleButton->setStyleSheet("background-color: green;");
    } else {
        toggleButton->setText("开始自动传输");
        toggleButton->setStyleSheet("");
    }
}

void FileTransferView::setTransferInterval(double interval) {
    intervalEntry->setValue(interval);
}

void FileTransferView::setSourceFolder(const QString &folder) {
    if (sourceEntry->text() != folder) {
        sourceEntry->setText(folder);
    }
}

void FileTransferView::setDestinationFolder(const QString &folder) {
    if (destinationEntry->text() != folder) {
        destinationEntry->setText(folder);
    }
}

void FileTransferView::setTransferButtonEnabled(bool enabled) {
    transferButton->setEnabled(enabled);
}
