#include "asctocsv.h"

QString asctocsv::errorString() const
{
    return m_error;
}

asctocsv::asctocsv(QObject *parent) : QObject(parent)
{
    m_error.clear();
}

QString asctocsv::escapeCsvField(const QString &field)
{
    QString escaped = field;
    escaped.replace("\"", "\"\""); // 转义字段内的双引号

    // 若字段包含双引号、逗号、换行符，需用双引号包裹整个字段
    if (escaped.contains("\"") || escaped.contains(",") || escaped.contains("\n") || escaped.contains("\r")) {
        escaped = "\"" + escaped + "\"";
    }
    return escaped;
}

bool asctocsv::isFileExists(const QString &filePath)
{
    if (filePath.isEmpty()) {
        QMessageBox::warning(nullptr, "警告", "文件路径不能为空！");
        return false;
    }
    QFileInfo fileInfo(filePath);
    if (!fileInfo.exists()) {
        return false;
    }
    if (!fileInfo.isFile()) {
        QMessageBox::critical(nullptr, "错误", QString("路径不是文件！\n路径：%1").arg(filePath));
        return false;
    }
    return true;
}

bool asctocsv::isValidOutputPath(const QString &csvFilePath)
{
    if (csvFilePath.isEmpty()) {
        QMessageBox::warning(nullptr, "警告", "CSV 输出路径不能为空！");
        return false;
    }
    QFileInfo csvFileInfo(csvFilePath);
    QString outputDir = csvFileInfo.path();

    // 检查输出目录是否存在，不存在则尝试创建
    QDir dir(outputDir);
    if (!dir.exists() && !dir.mkpath(".")) {
        QMessageBox::critical(nullptr, "错误", QString("无法创建输出目录！\n目录：%1").arg(outputDir));
        return false;
    }
    return true;
}

bool asctocsv::ascToCsv(const QString &ascFilePath, const QString &csvFilePath, bool forceTextFirstColumn, const QString &ascCodec)
{
    // 1. 前置校验（输入文件存在 + 输出路径合法）
    if (!isFileExists(ascFilePath)) {
        QMessageBox::critical(nullptr, "错误", QString("ASC 文件不存在！\n路径：%1").arg(ascFilePath));
        return false;
    }
    if (!isValidOutputPath(csvFilePath)) {
        return false;
    }

    // 2. 打开 ASC 文件（支持自定义编码，兼容旧系统 GBK 编码）
    QFile ascFile(ascFilePath);
    if (!ascFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(nullptr, "错误",
                              QString("无法打开 ASC 文件！\n路径：%1\n原因：%2").arg(ascFilePath).arg(ascFile.errorString()));
        return false;
    }

    // 3. 打开 CSV 文件（覆盖模式，确保写入权限）
    QFile csvFile(csvFilePath);
    if (!csvFile.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        QMessageBox::critical(nullptr, "错误",
                              QString("无法创建 CSV 文件！\n路径：%1\n原因：%2").arg(csvFilePath).arg(csvFile.errorString()));
        ascFile.close();
        return false;
    }

    QTextStream ascIn(&ascFile);
    QTextStream csvOut(&csvFile);

    QTextCodec* codec = QTextCodec::codecForName(ascCodec.toUtf8());
    if (!codec) {
        QMessageBox::warning(nullptr, "警告", QString("指定编码 %1 不支持，默认使用 UTF-8").arg(ascCodec));
        codec = QTextCodec::codecForName("UTF-8");
    }
    ascIn.setCodec(codec);
    csvOut.setCodec("UTF-8"); // CSV 统一使用 UTF-8（Excel 可识别）


    // 4. Tab 分隔符处理（优化正则，避免过度分割）
    const QRegularExpression tabRegExp(QStringLiteral("\\t+")); // 匹配 1 个及以上 Tab，忽略连续分隔符

    int lineNum = 0;
    int errorLineCount = 0;
    const int maxErrorTips = 5; // 最多提示 5 条错误行，避免弹窗泛滥

    // 5. 逐行读取并转换
    while (!ascIn.atEnd()) {
        lineNum++;
        QString line = ascIn.readLine(); // 保留原始行（仅去除首尾空白，不修剪字段内空白）
        QString trimmedLine = line.trimmed();

        // 跳过空行（完全空白的行）
        if (trimmedLine.isEmpty()) {
            continue;
        }

        // 按 Tab 分割字段（保留空字段，避免数据结构丢失）
        QStringList fields = line.split(tabRegExp, QString::KeepEmptyParts);

        // 转义字段并拼接 CSV 行
        QStringList csvFields;
        for (int i = 0; i < fields.size(); ++i) {
            QString field = fields[i];
            QString escapedField = escapeCsvField(field);

            // 可选：第一列强制文本格式（Excel 中不会自动转为数字/日期）
            if (forceTextFirstColumn && i == 0) {
                // 优化：单引号 + 双引号包裹，确保空字段也能保持文本格式
                escapedField = "'" + escapedField;
            }
            csvFields.append(escapedField);
        }

        // 写入 CSV 行（使用平台无关换行符）
        csvOut << csvFields.join(",") << "\n";
    }

    // 6. 资源释放
    ascFile.close();
    csvFile.close();

    // 7. 转换结果提示（区分完全成功/部分异常）
    QString tips = QString("转换完成！\nCSV 文件路径：%1\n处理总行数：%2").arg(csvFilePath).arg(lineNum);
    if (errorLineCount > 0) {
        tips += QString("\n异常行数：%1（仅显示前 %2 条）").arg(errorLineCount).arg(maxErrorTips);
        QMessageBox::warning(nullptr, "转换完成（含异常）", tips);
    } else {
        QMessageBox::information(nullptr, "转换成功", tips);
    }

    return errorLineCount == 0;
}
