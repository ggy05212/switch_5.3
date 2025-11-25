#include "switch_5_widget.h"
#include "ui_switch_5_widget.h"

Switch_5_Widget::Switch_5_Widget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Switch_5_Widget)
{
    ui->setupUi(this);
    initWidget();
}

Switch_5_Widget::~Switch_5_Widget()
{
    delete ui;
}
void Switch_5_Widget::initWidget()
{
    transform_table_widget = new Transform_Table_Widget;

    ui->stackedWidget->addWidget(transform_table_widget);
}

void Switch_5_Widget::on_AddFileButton_clicked()
{
    // 打开文件选择对话框
    QStringList filePaths = QFileDialog::getOpenFileNames(
                this,
                tr("选择文件"),
                QDir::homePath(),
                 tr("ASC 文件 (*.asc)")
                );

    if (filePaths.isEmpty()) {
        return; // 用户取消选择
    }

    // 遍历选中的文件并添加到表格
    foreach (const auto& filePath, filePaths) {
        QFileInfo fileInfo(filePath);
        transform_table_widget->addtableWidgetItem(fileInfo);
    }
}

void Switch_5_Widget::on_ClearFileButton_clicked()
{
    transform_table_widget->clear();
}

void Switch_5_Widget::on_TransButton_clicked()
{
    // 获取表格中所有文件的QFileInfo
      QList<QFileInfo> fileInfos = transform_table_widget->getAllFileInfos();
      if (fileInfos.isEmpty()) {
          QMessageBox::warning(this, "提示", "请先添加ASC文件！");
          return;
      }

      // 选择CSV保存目录
      QString saveDir = QFileDialog::getExistingDirectory(
          this, "选择CSV保存目录", QDir::homePath());
      if (saveDir.isEmpty()) {
          return; // 用户取消选择
      }

      // 逐个转换文件
      foreach (const QFileInfo& info, fileInfos) {
          QString ascPath = info.filePath();
          // 生成CSV文件名（与ASC同名，替换后缀）
          QString csvFileName = info.baseName() + ".csv";
          QString csvPath = QDir(saveDir).filePath(csvFileName);

          // 执行转换
          bool success = s1.ascToCsv(ascPath, csvPath);
          if (!success) {
              QMessageBox::warning(this, "转换失败",
                  QString("文件 %1 转换失败：%2")
                  .arg(info.fileName())
                  .arg(s1.errorString()));
          }
      }
}
