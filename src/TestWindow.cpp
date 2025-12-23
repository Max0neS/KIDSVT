#include "TestWindow.h"
#include "InfoWindow.h"
#include "NotificationManager.h"
#include "Tests.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <Qt>
#include <QDateTime>
#include <QSplitter>
#include <QScrollBar>

TestWindow::TestWindow(Memory *mem, QWidget *parent)
    : QMainWindow(parent), memory(mem), infoWindow(nullptr), notificationManager(nullptr)
{
    auto *w = new QWidget();
    auto *mainLayout = new QVBoxLayout(w);
    mainLayout->setSpacing(12);
    mainLayout->setContentsMargins(12, 12, 12, 12);

    // === ПАНЕЛЬ УПРАВЛЕНИЯ ===
    auto *controlPanel = new QWidget();
    controlPanel->setStyleSheet(
        "QWidget {"
        "  background-color: #36383F;"
        "  border-radius: 8px;"
        "  padding: 8px;"
        "}"
        );
    auto *controlLayout = new QHBoxLayout(controlPanel);
    controlLayout->setSpacing(10);

    auto *testLabel = new QLabel("Выбор теста:");
    testLabel->setStyleSheet("color: #E0E0E0; font-weight: bold; font-size: 13px; background: transparent; padding: 0;");

    testComboBox = new QComboBox();
    testComboBox->addItem("Zero-One");
    testComboBox->addItem("Checkerboard");
    testComboBox->addItem("March C-");
    testComboBox->addItem("Read-Disturb");
    testComboBox->setMinimumHeight(36);
    testComboBox->setMinimumWidth(150);
    testComboBox->setStyleSheet(
        "QComboBox {"
        "  background-color: #2B2D31;"
        "  color: #E0E0E0;"
        "  border: 2px solid #404248;"
        "  border-radius: 6px;"
        "  padding: 6px 12px;"
        "  font-size: 13px;"
        "}"
        "QComboBox:hover {"
        "  border: 2px solid #8B5CF6;"
        "}"
        "QComboBox::drop-down {"
        "  border: none;"
        "  width: 30px;"
        "}"
        "QComboBox QAbstractItemView {"
        "  background-color: #2B2D31;"
        "  color: #E0E0E0;"
        "  selection-background-color: #8B5CF6;"
        "  border: 2px solid #404248;"
        "}"
        );

    infoBtn = new QPushButton("ℹ");
    infoBtn->setToolTip("Информация о выбранном тесте");
    infoBtn->setFixedSize(36, 36);
    infoBtn->setStyleSheet(
        "QPushButton {"
        "  background-color: #3498db;"
        "  color: #FFFFFF;"
        "  border: none;"
        "  border-radius: 18px;"
        "  font-weight: bold;"
        "  font-size: 18px;"
        "}"
        "QPushButton:hover {"
        "  background-color: #2980b9;"
        "}"
        "QPushButton:pressed {"
        "  background-color: #21618c;"
        "}"
        );
    connect(infoBtn, &QPushButton::clicked, this, &TestWindow::showTestInfo);

    runBtn = new QPushButton("▶ Запустить тест");
    runBtn->setMinimumWidth(160);
    runBtn->setMinimumHeight(36);
    runBtn->setStyleSheet(
        "QPushButton {"
        "  background-color: #8B5CF6;"
        "  color: #FFFFFF;"
        "  border: none;"
        "  border-radius: 6px;"
        "  padding: 8px 16px;"
        "  font-weight: bold;"
        "  font-size: 13px;"
        "}"
        "QPushButton:hover {"
        "  background-color: #7C3AED;"
        "}"
        "QPushButton:pressed {"
        "  background-color: #6D28D9;"
        "}"
        );
    connect(runBtn, &QPushButton::clicked, this, &TestWindow::runSelectedTest);

    controlLayout->addWidget(testLabel);
    controlLayout->addWidget(testComboBox, 1);
    controlLayout->addWidget(infoBtn);
    controlLayout->addWidget(runBtn);

    mainLayout->addWidget(controlPanel);

    // === ЛОГ ТЕСТИРОВАНИЯ ===
    logView = new QListWidget();
    logView->setStyleSheet(
        "QListWidget {"
        "  font-family: 'Consolas', 'Courier New', monospace;"
        "  font-size: 11pt;"
        "  background: #1E1F22;"
        "  color: #E0E0E0;"
        "  border: 2px solid #404248;"
        "  border-radius: 8px;"
        "  padding: 12px;"
        "}"
        "QListWidget::item {"
        "  border: none;"
        "  padding: 2px 0px;"
        "}"
        "QScrollBar:vertical {"
        "  background: #2B2D31;"
        "  width: 12px;"
        "  border-radius: 6px;"
        "}"
        "QScrollBar::handle:vertical {"
        "  background: #404248;"
        "  border-radius: 6px;"
        "}"
        "QScrollBar::handle:vertical:hover {"
        "  background: #8B5CF6;"
        "}"
        );
    mainLayout->addWidget(logView, 1);

    // === КНОПКА ИСТОРИИ ===
    historyBtn = new QPushButton("📋 История тестов");
    historyBtn->setMinimumHeight(40);
    historyBtn->setStyleSheet(
        "QPushButton {"
        "  background-color: #36383F;"
        "  color: #E0E0E0;"
        "  border: 2px solid #404248;"
        "  border-radius: 6px;"
        "  padding: 8px;"
        "  font-weight: bold;"
        "  font-size: 13px;"
        "}"
        "QPushButton:hover {"
        "  background-color: #40444B;"
        "  border: 2px solid #8B5CF6;"
        "}"
        "QPushButton:pressed {"
        "  background-color: #2B2D31;"
        "}"
        );
    connect(historyBtn, &QPushButton::clicked, this, &TestWindow::showTestHistory);
    mainLayout->addWidget(historyBtn);

    testHistory = new QListWidget();
    testHistory->setVisible(false);

    setWindowTitle("Тестирование памяти");
    resize(800, 600);
    setMinimumSize(700, 500);
    setCentralWidget(w);

    notificationManager = new NotificationManager(this);

    // Приветственное сообщение
    addStyledLogItem("╔════════════════════════════════════════════════════╗", "#8B5CF6", true, 11);
    addStyledLogItem("║       СИСТЕМА ТЕСТИРОВАНИЯ ПАМЯТИ v1.0            ║", "#A78BFA", true, 11);
    addStyledLogItem("╚════════════════════════════════════════════════════╝", "#8B5CF6", true, 11);
    addLogItem("");
    addStyledLogItem("[i] Выберите тест и нажмите 'Запустить тест'", "#808080", false, 11);
    addStyledLogItem(QString("[i] Текущий размер памяти: %1 ячеек").arg(memory->size()), "#808080", false, 11);
    addLogItem("");
}

void TestWindow::addLogItem(const QString &text)
{
    auto *item = new QListWidgetItem(text);
    QFont font("Consolas", 11);
    item->setFont(font);
    logView->addItem(item);
    logView->scrollToBottom();
}

void TestWindow::addStyledLogItem(const QString &text, const QString &color, bool bold, int fontSize)
{
    auto *item = new QListWidgetItem(text);

    QFont font("Consolas", fontSize);
    if (bold) {
        font.setBold(true);
    }
    item->setFont(font);
    item->setForeground(QColor(color));

    logView->addItem(item);
    logView->scrollToBottom();
}

void TestWindow::addHistoryItem(const QString &testName, bool passed, int errors)
{
    QString time = QDateTime::currentDateTime().toString("hh:mm:ss");
    QString item;

    if (passed)
    {
        item = QString("%1 | %2 | ✅ ПРОЙДЕН").arg(time, testName);
    }
    else
    {
        item = QString("%1 | %2 | ❌ %3 ошибок").arg(time, testName).arg(errors);
    }

    testHistory->insertItem(0, item);
}

void TestWindow::showTestHistory()
{
    if (testHistory->count() == 0)
    {
        logView->clear();
        addStyledLogItem("═══════════════════════════════════════════", "#ffa500", true, 11);
        addStyledLogItem("ИСТОРИЯ ПУСТА", "#ffa500", true, 11);
        addStyledLogItem("═══════════════════════════════════════════", "#ffa500", true, 11);
        addLogItem("");
        addStyledLogItem("Запустите хотя бы один тест для создания истории.", "#808080", false, 11);
        return;
    }

    if (infoWindow)
    {
        infoWindow->close();
        infoWindow->deleteLater();
    }

    QString historyText;
    for (int i = 0; i < testHistory->count(); ++i)
    {
        historyText += testHistory->item(i)->text() + "\n";
    }

    infoWindow = new InfoWindow("История всех тестов", historyText, this);
    infoWindow->show();
}

void TestWindow::showTestInfo()
{
    QString testName = testComboBox->currentText();
    QString title = getTestTitle(testName);
    QString description = getTestDescription(testName);

    if (infoWindow)
    {
        infoWindow->close();
        infoWindow->deleteLater();
    }

    infoWindow = new InfoWindow(title, description, this);
    infoWindow->show();
}

QString TestWindow::getTestTitle(const QString &testName)
{
    if (testName == "Zero-One")
        return "ℹ Тест Zero-One";
    if (testName == "Checkerboard")
        return "ℹ Тест Checkerboard";
    if (testName == "March C-")
        return "ℹ Тест March C-";
    if (testName == "Read-Disturb")
        return "ℹ Тест Read-Disturb";
    return testName;
}

QString TestWindow::getTestDescription(const QString &testName)
{
    if (testName == "Zero-One")
    {
        return "Тест «нулей и единиц» (Zero-One Test)\n\n"
               "Назначение:\n"
               "Обнаружение SAF, части TF, а также выявление некоторых ошибок адресации.\n\n"
               "Последовательность:\n"
               "1. Записать во все ячейки 0\n"
               "2. Прочитать и проверить\n"
               "3. Записать во все ячейки 1\n"
               "4. Прочитать и проверить\n\n"
               "Покрытие ошибок:\n"
               "✓ Stuck-At Fault (SAF)\n"
               "✓ Часть Transition Fault (TF)\n"
               "✓ Простейшие Address Decoder Faults (ADF)";
    }
    else if (testName == "Checkerboard")
    {
        return "Checkerboard-тест («шахматная маска»)\n\n"
               "Назначение:\n"
               "Выявление межъячеечных неисправностей, особенно coupling-эффектов.\n\n"
               "Последовательность:\n"
               "1. Записать чередующийся паттерн 101010…\n"
               "2. Проверить\n"
               "3. Записать инверсию 010101…\n"
               "4. Проверить\n\n"
               "Покрытие ошибок:\n"
               "✓ Coupling faults (CF)\n"
               "✓ Ошибки соседства\n"
               "✓ Некоторые ADF и динамические ошибки";
    }
    else if (testName == "March C-")
    {
        return "Маршевый тест March C-\n\n"
               "Назначение:\n"
               "Эффективная проверка памяти на широкий спектр дефектов.\n\n"
               "Последовательность:\n"
               "1. Проход вперёд: записать 0\n"
               "2. Проход вперёд: прочитать 0, записать 1\n"
               "3. Проход назад: прочитать 1, записать 0\n"
               "4. Проход назад: прочитать 0\n\n"
               "Покрытие ошибок:\n"
               "✓ SAF\n"
               "✓ TF\n"
               "✓ Несколько типов CF\n"
               "✓ ADF\n"
               "✓ Частично динамические ошибки";
    }
    else if (testName == "Read-Disturb")
    {
        return "Тест на многократное чтение (Read-Disturb Test)\n\n"
               "Назначение:\n"
               "Обнаружение динамических неисправностей.\n\n"
               "Описание:\n"
               "Для выбранных адресов выполняется серия последовательных\n"
               "чтений, после которых проверяется, сохранилось ли значение.\n\n"
               "Покрытие:\n"
               "✓ Read-disturb\n"
               "✓ Частично coupling faults";
    }
    return "Неизвестный тест";
}

void TestWindow::runSelectedTest()
{
    logView->clear();

    int index = testComboBox->currentIndex();
    QString testName = testComboBox->itemText(index);

    // === ЗАГОЛОВОК ТЕСТА ===
    addStyledLogItem("╔════════════════════════════════════════════════════╗", "#8B5CF6", true, 11);
    addStyledLogItem(QString("║  ЗАПУСК: %1").arg(testName.leftJustified(44)), "#A78BFA", true, 11);
    addStyledLogItem(QString("║  %1").arg(QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss").leftJustified(48)), "#808080", false, 11);
    addStyledLogItem(QString("║  Размер памяти: %1 ячеек").arg(QString::number(memory->size()).leftJustified(31)), "#808080", false, 11);
    addStyledLogItem("╚════════════════════════════════════════════════════╝", "#8B5CF6", true, 11);
    addLogItem("");

    // === ВЫПОЛНЕНИЕ ТЕСТА ===
    addStyledLogItem(">>> Выполнение теста...", "#A78BFA", true, 11);
    addLogItem("");

    TestResult r;
    if (testName == "Zero-One")
    {
        r = Tests::ZeroOne(*memory);
    }
    else if (testName == "Checkerboard")
    {
        r = Tests::Checkerboard(*memory);
    }
    else if (testName == "March C-")
    {
        r = Tests::MarchC(*memory);
    }
    else if (testName == "Read-Disturb")
    {
        r = Tests::ReadDisturb(*memory);
    }

    // === РЕЗУЛЬТАТЫ ===
    addStyledLogItem("──────────────────────────────────────────────────", "#404248", false, 11);
    addStyledLogItem("РЕЗУЛЬТАТЫ ТЕСТИРОВАНИЯ", "#A78BFA", true, 11);
    addStyledLogItem("──────────────────────────────────────────────────", "#404248", false, 11);
    addLogItem("");

    if (r.errors == 0)
    {
        // === УСПЕХ ===
        addStyledLogItem("╔═══════════════════════════════════════╗", "#2ecc71", true, 11);
        addStyledLogItem("║     ТЕСТ ПРОЙДЕН УСПЕШНО!            ║", "#2ecc71", true, 11);
        addStyledLogItem("╚═══════════════════════════════════════╝", "#2ecc71", true, 11);
        addLogItem("");
        addStyledLogItem("  [OK] Неисправности не обнаружены", "#2ecc71", true, 11);
        addStyledLogItem("  [OK] Память работает корректно", "#2ecc71", true, 11);
        addStyledLogItem("  [OK] Все проверки пройдены", "#2ecc71", true, 11);

        addHistoryItem(testName, true, 0);
        notificationManager->showNotification(
            QString("✅ %1 - тест ПРОЙДЕН").arg(testName)
            );
    }
    else
    {
        // === ОШИБКИ ===
        addStyledLogItem("╔═══════════════════════════════════════╗", "#e74c3c", true, 11);
        addStyledLogItem(QString("║  ОБНАРУЖЕНО ОШИБОК: %1").arg(QString::number(r.errors).leftJustified(16)), "#ff6b6b", true, 11);
        addStyledLogItem("╚═══════════════════════════════════════╝", "#e74c3c", true, 11);
        addLogItem("");

        addStyledLogItem("ДЕТАЛИ ОБНАРУЖЕННЫХ ОШИБОК:", "#ff6b6b", true, 11);
        addLogItem("");

        int displayCount = std::min((int)r.log.size(), 30);
        for (int i = 0; i < displayCount; ++i)
        {
            QString logEntry = QString::fromStdString(r.log[i]);
            addStyledLogItem(QString("  [%1] %2").arg(i + 1, 3, 10, QChar('0')).arg(logEntry), "#ff8080", false, 11);
        }

        if (r.log.size() > 30)
        {
            addLogItem("");
            addStyledLogItem(QString("  [!] Показано первых %1 из %2 ошибок").arg(displayCount).arg(r.log.size()), "#ffa500", true, 11);
            addStyledLogItem(QString("  [!] Скрыто ещё %1 записей").arg(r.log.size() - 30), "#ffa500", false, 11);
        }

        addHistoryItem(testName, false, r.errors);
        notificationManager->showNotification(
            QString("❌ %1 - найдено %2 ошибок").arg(testName).arg(r.errors)
            );
    }

    // === ЗАВЕРШЕНИЕ ===
    addLogItem("");
    addStyledLogItem("══════════════════════════════════════════════════", "#8B5CF6", true, 11);
    addStyledLogItem("ТЕСТ ЗАВЕРШЁН", "#A78BFA", true, 11);
    addStyledLogItem(QString("Время: %1").arg(QDateTime::currentDateTime().toString("hh:mm:ss")), "#808080", false, 11);
    addStyledLogItem("══════════════════════════════════════════════════", "#8B5CF6", true, 11);
}
