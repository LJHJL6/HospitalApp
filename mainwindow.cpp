#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QDialog>
#include <QFormLayout>
#include <QLineEdit>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QSqlRecord>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // 程序启动时，调用函数初始化数据库
    initDatabase();
}

MainWindow::~MainWindow()
{
    delete ui;
}

// 实现数据库连接与建表逻辑
void MainWindow::initDatabase()
{
    // 1. 添加 SQLite 驱动
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");

    // 2. 设置数据库文件路径 (注意：这里使用了正斜杠 /)
    db.setDatabaseName("hospital.db");

    // 3. 尝试打开数据库
    if (!db.open()) {
        QMessageBox::critical(this, "数据库连接失败", db.lastError().text());
        return;
    }
    qDebug() << "数据库连接成功！";

    // 4. 执行建表 SQL 语句 (IF NOT EXISTS 保证不会因为重复创建而报错)
    QSqlQuery query;

    // 创建 User 表
    QString createUser = "CREATE TABLE IF NOT EXISTS User ("
                         "ID TEXT PRIMARY KEY, "
                         "FULLNAME TEXT, "
                         "USERNAME TEXT UNIQUE, "
                         "PASSWORD TEXT)";
    if (!query.exec(createUser)) {
        qDebug() << "创建 User 表失败:" << query.lastError().text();
    }

    // 插入默认管理员账号 (INSERT OR IGNORE 保证如果已经有了就不会重复插入)
    query.exec("INSERT OR IGNORE INTO User VALUES ('U001', '管理员', 'admin', '123456')");

    // 创建 Patient 表
    QString createPatient = "CREATE TABLE IF NOT EXISTS Patient ("
                            "ID TEXT PRIMARY KEY, "
                            "ID_CARD TEXT, "
                            "NAME TEXT NOT NULL, "
                            "SEX INTEGER, "
                            "DOB TEXT, "
                            "HEIGHT REAL, "
                            "WEIGHT REAL, "
                            "MOBILEPHONE TEXT, "
                            "AGE INTEGER, "
                            "CREATEDTIMESTAMP TEXT)";
    if (!query.exec(createPatient)) {
        qDebug() << "创建 Patient 表失败:" << query.lastError().text();
    }

    qDebug() << "数据库初始化完毕！";

    // --- 以下是新增的模型绑定代码 ---

    // 临时插入一条测试数据，方便你马上看到效果 (如果表里已经有了，就不会重复插)
    query.exec("INSERT OR IGNORE INTO Patient (ID, NAME, SEX, DOB, HEIGHT, WEIGHT, MOBILEPHONE) "
               "VALUES ('P001', '张三', 1, '2000-01-01', 175.5, 65.0, '13800138000')");

    // 1. 创建数据库模型，并绑定到当前数据库连接
    m_patientModel = new QSqlTableModel(this, QSqlDatabase::database());
    m_patientModel->setTable("Patient"); // 绑定 Patient 表

    // 2. 设置编辑策略：手动提交（即界面上改了数据，必须调用 submitAll() 才真正保存到数据库）
    m_patientModel->setEditStrategy(QSqlTableModel::OnManualSubmit);

    // 3. 加载数据
    m_patientModel->select();

    // 4. 设置中文表头
    m_patientModel->setHeaderData(m_patientModel->fieldIndex("ID"), Qt::Horizontal, "ID");
    m_patientModel->setHeaderData(m_patientModel->fieldIndex("NAME"), Qt::Horizontal, "姓名");
    m_patientModel->setHeaderData(m_patientModel->fieldIndex("SEX"), Qt::Horizontal, "性别(1男0女)");
    m_patientModel->setHeaderData(m_patientModel->fieldIndex("DOB"), Qt::Horizontal, "出生日期");
    m_patientModel->setHeaderData(m_patientModel->fieldIndex("HEIGHT"), Qt::Horizontal, "身高");
    m_patientModel->setHeaderData(m_patientModel->fieldIndex("WEIGHT"), Qt::Horizontal, "体重");
    m_patientModel->setHeaderData(m_patientModel->fieldIndex("MOBILEPHONE"), Qt::Horizontal, "手机号");

    // 5. 将模型绑定到界面的 TableView 上
    ui->tableView->setModel(m_patientModel);

    // 6. 设置表格的一些基础属性（整行选中、不自动换行等）
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers); // 双击默认不可编辑，通过按钮修改
    ui->tableView->setAlternatingRowColors(true); // 隔行变色，好看点

    // 隐藏不需要的列（比如身份证、创建时间等，屏幕放不下）
    ui->tableView->hideColumn(m_patientModel->fieldIndex("ID_CARD"));
    ui->tableView->hideColumn(m_patientModel->fieldIndex("AGE"));
    ui->tableView->hideColumn(m_patientModel->fieldIndex("CREATEDTIMESTAMP"));

    qDebug() << "患者模型绑定成功！";

    // 临时插入多条样本数据用于测试和实验截图
    query.exec("INSERT OR IGNORE INTO Patient (ID, ID_CARD, NAME, SEX, DOB, HEIGHT, WEIGHT, MOBILEPHONE, AGE) "
               "VALUES ('P001', '440106199001011234', '张三', 1, '1990-01-01', 175.5, 65.0, '13800138000', 34)");
    query.exec("INSERT OR IGNORE INTO Patient (ID, ID_CARD, NAME, SEX, DOB, HEIGHT, WEIGHT, MOBILEPHONE, AGE) "
               "VALUES ('P002', '440106199505055678', '李四', 1, '1995-05-05', 178.0, 70.5, '13912345678', 29)");
    query.exec("INSERT OR IGNORE INTO Patient (ID, ID_CARD, NAME, SEX, DOB, HEIGHT, WEIGHT, MOBILEPHONE, AGE) "
               "VALUES ('P003', '440106199808083456', '王美丽', 0, '1998-08-08', 162.0, 50.0, '13687654321', 26)");
    query.exec("INSERT OR IGNORE INTO Patient (ID, ID_CARD, NAME, SEX, DOB, HEIGHT, WEIGHT, MOBILEPHONE, AGE) "
               "VALUES ('P004', '440106200010109012', '张小华', 1, '2000-10-10', 180.0, 75.0, '15011112222', 24)");
    query.exec("INSERT OR IGNORE INTO Patient (ID, ID_CARD, NAME, SEX, DOB, HEIGHT, WEIGHT, MOBILEPHONE, AGE) "
               "VALUES ('P005', '440106200202027890', '张丽丽', 0, '2002-02-02', 165.0, 52.0, '18955556666', 22)");
    query.exec("INSERT OR IGNORE INTO Patient (ID, ID_CARD, NAME, SEX, DOB, HEIGHT, WEIGHT, MOBILEPHONE, AGE) "
               "VALUES ('P006', '44010619851111321X', '赵六', 1, '1985-11-11', 172.0, 68.0, '13799998888', 39)");
}
void MainWindow::on_btnLogin_clicked()
{
    // 1. 获取用户输入并去除两端空格
    QString username = ui->editUsername->text().trimmed();
    QString password = ui->editPassword->text();

    // 2. 检查空输入
    if (username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "提示", "用户名和密码不能为空！");
        return;
    }

    // 3. 使用 QSqlQuery 参数化查询数据库（防止 SQL 注入）
    QSqlQuery query;
    query.prepare("SELECT FULLNAME FROM User WHERE USERNAME = :username AND PASSWORD = :password");
    query.bindValue(":username", username);
    query.bindValue(":password", password);

    if (!query.exec()) {
        QMessageBox::critical(this, "数据库错误", query.lastError().text());
        return;
    }

    // 4. 判断查询结果
    if (query.next()) {
        // 查到记录了，说明登录成功
        m_currentUserName = query.value(0).toString(); // 获取 FULLNAME
        QMessageBox::information(this, "登录成功", "欢迎您，" + m_currentUserName + "！");

        // 切换到欢迎页 (index 1 是 pageWelcome)
        ui->stackedWidget->setCurrentWidget(ui->pageWelcome); // 直接指定切换到欢迎页对象

        // 登录成功后，顺手把密码框清空，好习惯
        ui->editPassword->clear();
    } else {
        // 没查到，说明账号或密码错误
        QMessageBox::warning(this, "登录失败", "用户名或密码错误，请重试！");
        ui->editPassword->clear();
        ui->editPassword->setFocus(); // 光标回到密码框，方便重新输入
    }
}


void MainWindow::on_btnPatient_clicked()
{
    // 切换到患者管理页 (index 2 是 pagePatient)
    ui->stackedWidget->setCurrentWidget(ui->pagePatient);
}


void MainWindow::on_btnSearch_clicked()
{
    QString key = ui->editSearch->text().trimmed();

    if (key.isEmpty()) {
        // 如果搜索框为空，就清除过滤条件，显示所有数据
        m_patientModel->setFilter("");
    } else {
        // 按姓名或手机号模糊查询
        QString filter = QString("NAME LIKE '%%1%' OR MOBILEPHONE LIKE '%%1%'").arg(key);
        m_patientModel->setFilter(filter);
    }

    // 重新查询，刷新表格
    m_patientModel->select();

    // 如果没查到数据，给出提示
    if (m_patientModel->rowCount() == 0 && !key.isEmpty()) {
        QMessageBox::information(this, "查询结果", "没有找到匹配的患者记录。");
    }
}


void MainWindow::on_btnAdd_clicked()
{
    // 1. 纯代码生成一个输入对话框
    QDialog dlg(this);
    dlg.setWindowTitle("添加患者");
    QFormLayout *form = new QFormLayout(&dlg);
    QLineEdit *nameEdit = new QLineEdit(&dlg);
    QLineEdit *phoneEdit = new QLineEdit(&dlg);
    QComboBox *sexCombo = new QComboBox(&dlg);
    sexCombo->addItems({"女", "男"}); // 索引 0 是女，1 是男

    form->addRow("姓名 (必填):", nameEdit);
    form->addRow("性别:", sexCombo);
    form->addRow("手机号:", phoneEdit);

    QDialogButtonBox *btnBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dlg);
    form->addRow(btnBox);
    connect(btnBox, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    connect(btnBox, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);

    // 2. 如果用户点击了“确定”
    if (dlg.exec() == QDialog::Accepted) {
        // 检查必要字段
        if (nameEdit->text().trimmed().isEmpty()) {
            QMessageBox::warning(this, "警告", "姓名不能为空！");
            return;
        }

        // 3. 将数据写入模型
        QSqlRecord rec = m_patientModel->record();
        // 生成一个随机ID，比如 P + 毫秒时间戳
        rec.setValue("ID", "P" + QString::number(QDateTime::currentMSecsSinceEpoch()));
        rec.setValue("NAME", nameEdit->text().trimmed());
        rec.setValue("SEX", sexCombo->currentIndex());
        rec.setValue("MOBILEPHONE", phoneEdit->text().trimmed());
        rec.setValue("CREATEDTIMESTAMP", QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));

        m_patientModel->insertRecord(-1, rec); // -1 表示插入到最后

        // 4. 提交到数据库
        if (m_patientModel->submitAll()) {
            m_patientModel->select(); // 刷新表格
            QMessageBox::information(this, "成功", "添加成功！");
        } else {
            QMessageBox::critical(this, "错误", "保存失败：" + m_patientModel->lastError().text());
            m_patientModel->revertAll(); // 撤销缓存
        }
    }
}


void MainWindow::on_btnEdit_clicked()
{
    // 1. 检查有没有选中一行
    QModelIndex index = ui->tableView->currentIndex();
    if (!index.isValid()) {
        QMessageBox::warning(this, "提示", "请先在表格中选中一行！");
        return;
    }

    int row = index.row();
    QSqlRecord rec = m_patientModel->record(row); // 获取当前行的数据

    // 2. 弹出表单，填入当前数据
    QDialog dlg(this);
    dlg.setWindowTitle("修改患者信息");
    QFormLayout *form = new QFormLayout(&dlg);
    QLineEdit *nameEdit = new QLineEdit(rec.value("NAME").toString(), &dlg);
    QLineEdit *phoneEdit = new QLineEdit(rec.value("MOBILEPHONE").toString(), &dlg);
    QComboBox *sexCombo = new QComboBox(&dlg);
    sexCombo->addItems({"女", "男"});
    sexCombo->setCurrentIndex(rec.value("SEX").toInt());

    form->addRow("姓名 (必填):", nameEdit);
    form->addRow("性别:", sexCombo);
    form->addRow("手机号:", phoneEdit);

    QDialogButtonBox *btnBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dlg);
    form->addRow(btnBox);
    connect(btnBox, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    connect(btnBox, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);

    // 3. 如果用户点击了“确定”
    if (dlg.exec() == QDialog::Accepted) {
        if (nameEdit->text().trimmed().isEmpty()) {
            QMessageBox::warning(this, "警告", "姓名不能为空！");
            return;
        }

        // 4. 更新模型中的数据
        rec.setValue("NAME", nameEdit->text().trimmed());
        rec.setValue("SEX", sexCombo->currentIndex());
        rec.setValue("MOBILEPHONE", phoneEdit->text().trimmed());

        m_patientModel->setRecord(row, rec); // 把新数据设置回那一行

        // 5. 提交并刷新
        if (m_patientModel->submitAll()) {
            m_patientModel->select();
            QMessageBox::information(this, "成功", "修改成功！");
        } else {
            QMessageBox::critical(this, "错误", "修改失败：" + m_patientModel->lastError().text());
            m_patientModel->revertAll();
        }
    }
}


void MainWindow::on_btnDelete_clicked()
{
    // 1. 检查有没有选中
    QModelIndex index = ui->tableView->currentIndex();
    if (!index.isValid()) {
        QMessageBox::warning(this, "提示", "请先在表格中选中一行！");
        return;
    }

    int row = index.row();
    QString name = m_patientModel->record(row).value("NAME").toString();

    // 2. 弹出确认框 (实验要求的删除确认)
    auto ret = QMessageBox::question(this, "删除确认",
                                     QString("确定要删除患者【%1】吗？此操作不可恢复。").arg(name),
                                     QMessageBox::Yes | QMessageBox::No, QMessageBox::No);

    if (ret == QMessageBox::Yes) {
        // 3. 移除并提交
        m_patientModel->removeRow(row);
        if (m_patientModel->submitAll()) {
            m_patientModel->select(); // 刷新表格
            QMessageBox::information(this, "成功", "删除成功！");
        } else {
            QMessageBox::critical(this, "错误", "删除失败：" + m_patientModel->lastError().text());
            m_patientModel->revertAll(); // 撤销缓存
        }
    }
}

