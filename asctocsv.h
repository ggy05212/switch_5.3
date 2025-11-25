#ifndef ASCTOCSV_H
#define ASCTOCSV_H
#include <QString>
#include <QFile>
#include <QFileInfo>
#include <QTextStream>
#include <QMessageBox>
#include <QRegularExpression>
#include <QCoreApplication>
#include <QTextCodec>
#include <QObject>
#include <QDir>
#include <QDebug>
class asctocsv : public QObject
{
    Q_OBJECT
public:
    QString errorString() const;
    explicit asctocsv(QObject *parent = nullptr);
    QString escapeCsvField(const QString& field);
    bool isFileExists(const QString& filePath);
    bool isValidOutputPath(const QString& csvFilePath);
    bool ascToCsv(const QString& ascFilePath, const QString& csvFilePath,
                  bool forceTextFirstColumn = false, const QString& ascCodec = "UTF-8");
signals:

private:
    QString m_error; // 错误信息

public slots:
};

#endif // ASCTOCSV_H
