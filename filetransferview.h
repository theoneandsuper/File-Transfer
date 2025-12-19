#ifndef FILETRANSFERVIEW_H
#define FILETRANSFERVIEW_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QDoubleSpinBox>

class FileTransferView : public QWidget {
    Q_OBJECT

public:
    FileTransferView(QWidget* parent = nullptr);

    QLineEdit* sourceEntry;
    QLineEdit* destinationEntry;
    QDoubleSpinBox* intervalEntry;
    QPushButton* toggleButton;
    QPushButton* transferButton;

    void setAutoTransferStatus(bool enabled);
    void setTransferInterval(double interval);
    void setSourceFolder(const QString &folder);
    void setDestinationFolder(const QString &folder);
    void setTransferButtonEnabled(bool enabled);

signals:
    void sourceFolderSelected(const QString& folder);
    void destinationFolderSelected(const QString& folder);
    void transferIntervalChanged(double interval);
    void toggleAutoTransferClicked(const QString& sourceFolder, const QString& destinationFolder, double interval);
    void manualTransferClicked(const QString& sourceFolder, const QString& destinationFolder);
};

#endif // FILETRANSFERVIEW_H
