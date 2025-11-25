#include "transform_table_widget.h"
#include "ui_transform_table_widget.h"
Transform_Table_Widget::Transform_Table_Widget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Transform_Table_Widget)
{
    ui->setupUi(this);

    initTableWidget();
}

Transform_Table_Widget::~Transform_Table_Widget()
{
    delete ui;
}
void Transform_Table_Widget::initTableWidget()
{
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Fixed);

    ui->tableWidget->horizontalHeader()->setFixedHeight(50); //设置表头的高度为25

    // TableWidget->horizontalHeader()->setVisible(false);// 水平不可见

    ui->tableWidget->verticalHeader()->setVisible(false); //设置垂直头不可见,即左边序号不见

    ui->tableWidget->verticalHeader()->setDefaultSectionSize(60); //设置行高为10

    ui->tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);  //设置选择行为时每次一行

    ui->tableWidget->setFrameShape(QFrame::NoFrame); //设置无边框

    ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers); //设置表格内容不可编辑

    ui->tableWidget->setSelectionMode(QAbstractItemView::NoSelection);  //禁止QTableWidget中的单元格被选中

    ui->tableWidget->setShowGrid(false); //设置不显示格子线

    ui->tableWidget->setFocusPolicy(Qt::NoFocus);   //去除焦点框

    ui->tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);    //x先自适应宽度
     ui->tableWidget->setColumnHidden(6, true);

}
void Transform_Table_Widget::addtableWidgetItem(const QFileInfo& fileinfo)
{

    int row = ui->tableWidget->rowCount();

    ui->tableWidget->insertRow(row);

    ui->tableWidget->setItem(row,0,new QTableWidgetItem(QString::number(row+1)));

    ui->tableWidget->setItem(row,1,new QTableWidgetItem(fileinfo.fileName()));
    qint64 size = fileinfo.size();
    QString sizeStr;
    if(size<1024){
        sizeStr = QString("%1 B").arg(size);
    }
    else if (size<1024*1024) {
        sizeStr = QString("%1 KB").arg(size/1024.0,0,'f',1);

    }
    else if (size<1024*1024*1024) {
        sizeStr = QString("%1 MB").arg(size/(1024.0*1024),0,'f',1);
    }
    ui->tableWidget->setItem(row,2,new QTableWidgetItem(sizeStr));


    QString suffix = fileinfo.suffix();
    ui->tableWidget->setItem(row, 3, new QTableWidgetItem(suffix.isEmpty() ? "未知" : suffix));


    QTableWidgetItem *pathItem =new QTableWidgetItem(fileinfo.filePath());
    ui->tableWidget->setItem(row,6,pathItem);


    //添加进度条


    //添加删除按钮
    QPushButton *deleteBtn = new QPushButton("删除",this);
    deleteBtn->setProperty("row",row);
    QTableWidgetItem *btnItem = new QTableWidgetItem;
    ui->tableWidget->setItem(row,5,btnItem);
    ui->tableWidget->setCellWidget(row, 5, deleteBtn);

    // 关联点击信号到删除槽函数
      connect(deleteBtn, &QPushButton::clicked, this, &Transform_Table_Widget::onDeleteRow);

    ui->tableWidget->item(row,0)->setTextAlignment(Qt::AlignHCenter|Qt::AlignVCenter);

    ui->tableWidget->item(row,1)->setTextAlignment(Qt::AlignHCenter|Qt::AlignVCenter);

    ui->tableWidget->item(row,2)->setTextAlignment(Qt::AlignHCenter|Qt::AlignVCenter);

    ui->tableWidget->item(row,3)->setTextAlignment(Qt::AlignHCenter|Qt::AlignVCenter);

//    ui->tableWidget->item(row,4)->setTextAlignment(Qt::AlignHCenter|Qt::AlignVCenter);

    ui->tableWidget->item(row,5)->setTextAlignment(Qt::AlignHCenter|Qt::AlignVCenter);


}

void Transform_Table_Widget::clear()
{
    ui->tableWidget->setRowCount(0);
}

// 获取所有文件的QFileInfo
QList<QFileInfo> Transform_Table_Widget::getAllFileInfos() const
{
    QList<QFileInfo> fileInfos;
    int rowCount = ui->tableWidget->rowCount();
    for (int i = 0; i < rowCount; ++i) {
        QFileInfo info = getFileInfoAt(i);
        if (info.exists()) { // 验证文件存在性
            fileInfos.append(info);
        }
    }
    return fileInfos;
}
QFileInfo Transform_Table_Widget::getFileInfoAt(int row) const
{
    if (row < 0 || row >= ui->tableWidget->rowCount()) {
        return QFileInfo(); // 行号无效，返回空
    }
    // 从隐藏的第6列获取完整路径
    QTableWidgetItem* pathItem = ui->tableWidget->item(row, 6);
    if (!pathItem) {
        return QFileInfo();
    }
    return QFileInfo(pathItem->text()); // 用路径构建QFileInfo

}

void Transform_Table_Widget::onDeleteRow()
{
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
       if (btn) {
           // 获取按钮所在的行号
           int row = btn->property("row").toInt();
           // 移除该行
           ui->tableWidget->removeRow(row);

           // 更新序号列（如果需要）
           for(int i = 0; i < ui->tableWidget->rowCount(); i++) {
               ui->tableWidget->item(i, 0)->setText(QString::number(i + 1));
               // 更新剩余行中按钮的row属性
               QPushButton *b = qobject_cast<QPushButton*>(ui->tableWidget->cellWidget(i, 5));
               if (b) {
                   b->setProperty("row", i);
               }
           }
       }
}
