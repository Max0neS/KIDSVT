#include "MainWindow.h"
#include "TestWindow.h"
#include "CellFaultDialog.h"
#include "NotificationManager.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QBrush>
#include <QColor>
#include <QSpinBox>
#include <QLabel>
#include <QScrollArea>
#include <QFrame>
#include <QSizePolicy>
#include <QFont>
#include <cmath>
#include <cstdlib>
#include <QApplication>
#include <algorithm>
#include <QTimer>
#include <QLineEdit>
#include <QPainter>
#include <QSvgRenderer>

#include <QMainWindow>

#ifdef Q_OS_WIN
#include <windows.h>
#include <dwmapi.h>
#pragma comment(lib, "dwmapi.lib")
#endif

void setTitleBarColor(QWidget *widget, QColor color)
{
#ifdef Q_OS_WIN
    if (widget) {
        HWND hwnd = (HWND)widget->winId();

        // Конвертируем QColor в COLORREF (BGR формат)
        COLORREF titleBarColor = RGB(color.blue(), color.green(), color.red());

        // DWMWA_CAPTION_COLOR = 35 (только Windows 11)
        const DWORD DWMWA_CAPTION_COLOR = 35;

        DwmSetWindowAttribute(hwnd, DWMWA_CAPTION_COLOR,
                              &titleBarColor, sizeof(titleBarColor));
    }
#endif
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), memory(32), testWindow(nullptr), cellFaultDialog(nullptr),
    notificationManager(nullptr)
{
    auto *w = new QWidget();
    auto *mainLayout = new QVBoxLayout(w);
    mainLayout->setSpacing(8);
    mainLayout->setContentsMargins(8, 8, 8, 8);

    setTitleBarColor(this, QColor(0x1E, 0x1F, 0x22));

    // === ВЕРХНЯЯ ПАНЕЛЬ УПРАВЛЕНИЯ ===
    auto *topPanel = new QWidget();
    auto *topLayout = new QHBoxLayout(topPanel);
    topLayout->setSpacing(15);
    topLayout->setContentsMargins(0, 0, 0, 0);

    // Группа 1: Управление памятью
    auto *memoryGroup = new QWidget();
    auto *memoryLayout = new QHBoxLayout(memoryGroup);
    memoryLayout->setSpacing(8);
    memoryLayout->setContentsMargins(0, 0, 0, 0);

    auto *sizeLabel = new QLabel("Размер ОЗУ:");
    sizeBox = new QSpinBox();
    sizeBox->setRange(1, 1024);
    sizeBox->setValue(memory.size());
    sizeBox->setMinimumWidth(80);
    sizeBox->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    connect(sizeBox, &QSpinBox::editingFinished, this, &MainWindow::changeMemorySize);

    memoryLayout->addWidget(sizeLabel);
    memoryLayout->addWidget(sizeBox, 1);  // ИЗМЕНЕНО: добавлен stretch factor

    // Группа 2: Действия
    auto *actionsGroup = new QWidget();
    auto *actionsLayout = new QHBoxLayout(actionsGroup);
    actionsLayout->setSpacing(8);
    actionsLayout->setContentsMargins(0, 0, 0, 0);

    auto *btnGenerate = new QPushButton("Генерация ошибок");
    btnGenerate->setIcon(createBlackIcon(":/icons/img/add_diamond.svg"));
    btnGenerate->setIconSize(QSize(20, 20));
    btnGenerate->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);  // ДОБАВЛЕНО
    connect(btnGenerate, &QPushButton::clicked, this, &MainWindow::generateRandomFaults);

    clearFaultsBtn = new QPushButton("Очистить ошибки");
    clearFaultsBtn->setIcon(createBlackIcon(":/icons/img/delete.svg"));
    clearFaultsBtn->setIconSize(QSize(20, 20));
    clearFaultsBtn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);  // ДОБАВЛЕНО
    connect(clearFaultsBtn, &QPushButton::clicked, this, &MainWindow::clearAllFaults);

    actionsLayout->addWidget(btnGenerate, 1);  // ИЗМЕНЕНО: добавлен stretch factor
    actionsLayout->addWidget(clearFaultsBtn, 1);  // ИЗМЕНЕНО: добавлен stretch factor

    // Группа 3: Тестирование
    auto *testBtn = new QPushButton("Окно тестирования");
    testBtn->setIcon(createBlackIcon(":/icons/img/experiment.svg"));
    testBtn->setIconSize(QSize(20, 20));
    testBtn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);  // ДОБАВЛЕНО
    connect(testBtn, &QPushButton::clicked, this, &MainWindow::openTestWindow);

    // Собираем верхнюю панель - растягиваем каждую группу
    topLayout->addWidget(memoryGroup, 2);      // ИЗМЕНЕНО: stretch factor 2
    topLayout->addWidget(createVerticalSeparator(), 0);
    topLayout->addWidget(actionsGroup, 3);     // ИЗМЕНЕНО: stretch factor 3 (больше места)
    topLayout->addWidget(createVerticalSeparator(), 0);
    topLayout->addWidget(testBtn, 2);          // ИЗМЕНЕНО: stretch factor 2
    // topLayout->addStretch();  // УДАЛЕНО

    mainLayout->addWidget(topPanel);

    auto *separator = new QFrame();
    separator->setFrameShape(QFrame::HLine);
    separator->setFrameShadow(QFrame::Sunken);
    separator->setStyleSheet("background-color: #D0D0D0; max-height: 1px;");
    mainLayout->addWidget(separator);

    gridWidget = new QWidget();
    gridWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    currentPage = 0;
    pageSize = 0;
    totalPages = 1;

    mainLayout->addWidget(gridWidget, 1);

    auto *pageControls = new QHBoxLayout();
    pageControls->setSpacing(10);

    prevPageBtn = new QPushButton("◀ Назад");
    nextPageBtn = new QPushButton("Вперёд ▶");
    pageLabel = new QLabel("");
    pageLabel->setAlignment(Qt::AlignCenter);
    pageLabel->setStyleSheet("font-weight: bold; font-size: 13px;");

    prevPageBtn->setVisible(false);
    nextPageBtn->setVisible(false);
    pageLabel->setVisible(false);

    connect(prevPageBtn, &QPushButton::clicked, this, &MainWindow::goToPrevPage);
    connect(nextPageBtn, &QPushButton::clicked, this, &MainWindow::goToNextPage);

    pageControls->addStretch();
    pageControls->addWidget(prevPageBtn);
    pageControls->addWidget(pageLabel);
    pageControls->addWidget(nextPageBtn);
    pageControls->addStretch();

    mainLayout->addLayout(pageControls);

    setCentralWidget(w);

    setWindowTitle("Симуляция ОЗУ");
    resize(1200, 900);
    setMinimumSize(800, 600);

    raise();
    activateWindow();

    notificationManager = new NotificationManager(this);

    QTimer::singleShot(0, this, [this]() {
        refreshMemoryGrid();
    });
}

QIcon MainWindow::createBlackIcon(const QString& svgPath)
{
    QPixmap pixmap(20, 20);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    QSvgRenderer renderer(svgPath);
    renderer.render(&painter);
    painter.end();

    // Перекрашиваем в чёрный
    QPixmap blackPixmap = pixmap;
    QPainter colorPainter(&blackPixmap);
    colorPainter.setCompositionMode(QPainter::CompositionMode_SourceIn);
    colorPainter.fillRect(blackPixmap.rect(), QColor(255, 255, 255));
    colorPainter.end();

    return QIcon(blackPixmap);
}

QFrame* MainWindow::createVerticalSeparator()
{
    auto *separator = new QFrame();
    separator->setFrameShape(QFrame::VLine);
    separator->setFrameShadow(QFrame::Sunken);
    separator->setStyleSheet("background-color: #D0D0D0; max-width: 1px;");
    return separator;
}

void MainWindow::createMemoryGrid()
{
    for (auto *label : memoryLabels)
    {
        label->blockSignals(true);
        delete label;
    }
    memoryLabels.clear();

    if (gridWidget->layout())
    {
        QLayout *oldLayout = gridWidget->layout();
        delete oldLayout;
    }

    auto *layout = new QGridLayout(gridWidget);
    layout->setSpacing(2);
    layout->setContentsMargins(2, 2, 2, 2);

    int totalSize = memory.size();

    // === ФИКСИРОВАННЫЙ РАЗМЕР СТРАНИЦЫ ===
    pageSize = 200;  // Фиксированная пагинация

    // Пересчитываем пагинацию
    totalPages = (totalSize + pageSize - 1) / pageSize;
    if (currentPage >= totalPages)
        currentPage = std::max(0, totalPages - 1);

    int startIndex = currentPage * pageSize;
    int endIndex = std::min(startIndex + pageSize, totalSize);
    int pageCount = endIndex - startIndex;

    // Управление видимостью пагинации
    bool showPagination = (totalPages > 1);
    prevPageBtn->setVisible(showPagination);
    nextPageBtn->setVisible(showPagination);
    pageLabel->setVisible(showPagination);

    if (showPagination) {
        pageLabel->setText(QString("Страница %1 / %2").arg(currentPage + 1).arg(totalPages));
    }

    // === РАСЧЁТ ДОСТУПНОГО ПРОСТРАНСТВА ===
    QApplication::processEvents();

    int availableWidth = gridWidget->width() - 10;
    int availableHeight = gridWidget->height() - 10;
    int spacing = 2;

    // Константы размеров ячеек
    const int MIN_CELL_SIZE = 30;
    const int MAX_CELL_SIZE = 100;

    // === ОПТИМАЛЬНОЕ КОЛИЧЕСТВО СТОЛБЦОВ ===
    int cols;

    // Подбираем количество столбцов в зависимости от количества ячеек
    if (pageCount <= 16) {
        cols = std::min(4, pageCount);
    } else if (pageCount <= 64) {
        cols = 8;
    } else if (pageCount <= 144) {
        cols = 12;
    } else {
        // Для 200 ячеек оптимально 15-16 столбцов (примерно квадратная сетка)
        cols = static_cast<int>(std::ceil(std::sqrt(pageCount)));
        cols = std::max(12, std::min(cols, 20));  // От 12 до 20 столбцов
    }

    // Убеждаемся, что cols не больше количества ячеек
    cols = std::max(1, std::min(cols, pageCount));
    int rows = (pageCount + cols - 1) / cols;

    // === РАСЧЁТ РАЗМЕРА ЯЧЕЙКИ ===
    int cellSizeByWidth = (availableWidth - (cols - 1) * spacing) / cols;
    int cellSizeByHeight = (availableHeight - (rows - 1) * spacing) / rows;

    int cellSize = std::min(cellSizeByWidth, cellSizeByHeight);
    cellSize = std::max(MIN_CELL_SIZE, std::min(cellSize, MAX_CELL_SIZE));

    // === АДАПТИВНЫЙ РАЗМЕР ШРИФТА ===
    int fontSize;
    if (cellSize < 35) {
        fontSize = 7;
    } else if (cellSize < 45) {
        fontSize = 8;
    } else if (cellSize < 55) {
        fontSize = 9;
    } else if (cellSize < 70) {
        fontSize = 10;
    } else if (cellSize < 85) {
        fontSize = 11;
    } else {
        fontSize = 12;
    }

    memoryLabels.reserve(pageCount);

    // === СОЗДАНИЕ ЯЧЕЕК ===
    for (int i = 0; i < pageCount; ++i)
    {
        int globalIndex = startIndex + i;
        auto *label = new MemoryCell(globalIndex);

        label->setFixedSize(cellSize, cellSize);
        label->setAlignment(Qt::AlignCenter);

        label->setStyleSheet(
            "QLabel {"
            "  border: 2px solid #404248;"
            "  background-color: #2B2D31;"
            "  color: #E0E0E0;"
            "  border-radius: 4px;"
            "  font-weight: 600;"
            "}");

        QFont f = label->font();
        f.setPointSize(fontSize);
        f.setWeight(QFont::DemiBold);
        label->setFont(f);
        label->setToolTip(QString("Ячейка %1").arg(globalIndex));

        memoryLabels.push_back(label);
        connect(label, &MemoryCell::cellClicked, this, &MainWindow::onCellClicked);

        int row = i / cols;
        int col = i % cols;

        // Добавляем с выравниванием по центру
        layout->addWidget(label, row, col, Qt::AlignCenter);
    }

    // === НАСТРОЙКА РАСТЯЖЕНИЯ ===
    // Равномерное растяжение всех столбцов и строк
    for (int i = 0; i < cols; ++i)
    {
        layout->setColumnStretch(i, 1);
    }
    for (int i = 0; i < rows; ++i)
    {
        layout->setRowStretch(i, 1);
    }
}

void MainWindow::refreshMemoryGrid()
{
    createMemoryGrid();

    // Блокируем обновление для повышения производительности
    gridWidget->setUpdatesEnabled(false);

    for (int i = 0; i < static_cast<int>(memoryLabels.size()); ++i)
    {
        auto *label = memoryLabels[i];
        int globalIndex = label->getIndex();
        auto faults = memory.getFaultsAt(globalIndex);

        if (!faults.empty())
        {
            // Ячейки с ошибками - красный градиент
            label->setStyleSheet(
                "QLabel {"
                "  border: 2px solid #e74c3c;"
                "  background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
                "              stop:0 #ff6b6b, stop:1 #e74c3c);"
                "  color: #FFFFFF;"
                "  border-radius: 4px;"
                "  font-weight: 600;"
                "}"
                "QLabel:hover {"
                "  border: 3px solid #ff6b6b;"
                "  background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
                "              stop:0 #ff8080, stop:1 #ff5252);"
                "}");

            QStringList fstrs;
            for (auto &f : faults)
            {
                QString s = faultTypeToString(f.type);
                bool needsAux = false;
                switch (f.type)
                {
                case FaultType::CF_INVERT:
                case FaultType::CF_FORCE0:
                case FaultType::CF_FORCE1:
                case FaultType::CF_IDEM:
                case FaultType::ADF_ALIAS:
                case FaultType::ADF_MIRROR:
                case FaultType::WDF_FLIP:
                    needsAux = true;
                    break;
                default:
                    needsAux = false;
                    break;
                }
                if (needsAux && f.aux >= 0)
                {
                    s += QString("(%1)").arg(f.aux);
                }
                fstrs << s;
            }
            label->setToolTip(QString("Ячейка %1\n🔴 Ошибки: %2").arg(globalIndex).arg(fstrs.join(", ")));
        }
        else
        {
            // Обычные ячейки - тёмно-серый градиент
            label->setStyleSheet(
                "QLabel {"
                "  border: 2px solid #404248;"
                "  background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
                "              stop:0 #36383F, stop:1 #2B2D31);"
                "  color: #E0E0E0;"
                "  border-radius: 4px;"
                "  font-weight: 600;"
                "}"
                "QLabel:hover {"
                "  border: 2px solid #8B5CF6;"
                "  background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
                "              stop:0 #40444B, stop:1 #36383F);"
                "  color: #A78BFA;"
                "}");
            label->setToolTip(QString("Ячейка %1\n✓ Без ошибок").arg(globalIndex));
        }
    }

    // Включаем обновление и принудительно обновляем
    gridWidget->setUpdatesEnabled(true);
    gridWidget->update();
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);

    static QTimer* resizeTimer = nullptr;
    if (!resizeTimer) {
        resizeTimer = new QTimer(this);
        resizeTimer->setSingleShot(true);
        connect(resizeTimer, &QTimer::timeout, this, [this]() {
            if (!memoryLabels.empty()) {
                refreshMemoryGrid();
            }
        });
    }

    resizeTimer->start(150);  // Задержка для плавности
}

QString MainWindow::faultTypeToString(FaultType t)
{
    switch (t)
    {
    case FaultType::SAF0:
        return "SAF0";
    case FaultType::SAF1:
        return "SAF1";
    case FaultType::TF_0to1:
        return "TF_0to1";
    case FaultType::TF_1to0:
        return "TF_1to0";
    case FaultType::CF_INVERT:
        return "CF_INVERT";
    case FaultType::CF_FORCE0:
        return "CF_FORCE0";
    case FaultType::CF_FORCE1:
        return "CF_FORCE1";
    case FaultType::CF_IDEM:
        return "CF_IDEM";
    case FaultType::ADF_ALIAS:
        return "ADF_ALIAS";
    case FaultType::ADF_BLOCK:
        return "ADF_BLOCK";
    case FaultType::ADF_MIRROR:
        return "ADF_MIRROR";
    case FaultType::RDF_FLIP:
        return "RDF_FLIP";
    case FaultType::RDF_RESET0:
        return "RDF_RESET0";
    case FaultType::WDF_FLIP:
        return "WDF_FLIP";
    default:
        return "UNKNOWN";
    }
}

void MainWindow::clearAllFaults()
{
    memory.clearFaults();
    notificationManager->showNotification("✓ Все ошибки очищены");
    refreshMemoryGrid();
}

void MainWindow::changeMemorySize()
{
    int newSize = sizeBox->value();

    if (newSize == memory.size()) {
        return;
    }

    // Сохраняем фокус
    QWidget* focusedWidget = QApplication::focusWidget();
    bool hadFocus = (focusedWidget == sizeBox);

    // Сохраняем позицию курсора в QSpinBox
    int cursorPos = 0;
    QLineEdit* lineEdit = nullptr;
    if (hadFocus) {
        lineEdit = sizeBox->findChild<QLineEdit*>();
        if (lineEdit) {
            cursorPos = lineEdit->cursorPosition();
        }
    }

    memory.setSize(newSize);
    currentPage = 0;
    refreshMemoryGrid();

    // ВАЖНО: Восстанавливаем фокус ПОСЛЕ обновления сетки
    if (hadFocus) {
        sizeBox->setFocus();
        // Восстанавливаем позицию курсора
        if (lineEdit) {
            lineEdit->setCursorPosition(cursorPos);
        }
    }

    notificationManager->showNotification(
        QString("Размер ОЗУ изменён на %1 ячеек").arg(newSize));
}


void MainWindow::openTestWindow()
{
    if (!testWindow)
    {
        testWindow = new TestWindow(&memory, this);
    }
    testWindow->show();
    testWindow->raise();
    testWindow->activateWindow();
}

void MainWindow::onCellClicked(int index) {
    if (cellFaultDialog) {
        delete cellFaultDialog;
        cellFaultDialog = nullptr;
    }

    cellFaultDialog = new CellFaultDialog(&memory, index, this);
    cellFaultDialog->exec();

    // Отложенное обновление через QTimer
    QTimer::singleShot(0, this, [this]() {
        refreshMemoryGrid();
    });
}

void MainWindow::goToPrevPage()
{
    if (currentPage > 0)
    {
        currentPage -= 1;
        refreshMemoryGrid();
    }
}

void MainWindow::goToNextPage()
{
    if (currentPage + 1 < totalPages)
    {
        currentPage += 1;
        refreshMemoryGrid();
    }
}

void MainWindow::showCellInfo(int index)
{
    auto faults = memory.getFaultsAt(index);
    QString info = QString("Ячейка #%1: ").arg(index);

    if (faults.empty())
    {
        info += "Нет ошибок";
    }
    else
    {
        info += QString("Найдено %1 ошибок").arg(faults.size());
        info += " (";
        QStringList faultStrs;
        for (auto &f : faults)
        {
            QString faultStr = faultTypeToString(f.type);
            bool needsAux = false;
            switch (f.type)
            {
            case FaultType::CF_INVERT:
            case FaultType::CF_FORCE0:
            case FaultType::CF_FORCE1:
            case FaultType::CF_IDEM:
            case FaultType::ADF_ALIAS:
            case FaultType::ADF_MIRROR:
            case FaultType::WDF_FLIP:
                needsAux = true;
                break;
            default:
                needsAux = false;
                break;
            }
            if (needsAux && f.aux >= 0)
            {
                faultStr += QString("(%1)").arg(f.aux);
            }
            faultStrs << faultStr;
        }
        info += faultStrs.join(", ") + ")";
    }

    notificationManager->showNotification(info);
}

void MainWindow::generateRandomFaults()
{
    if (memory.size() == 0)
    {
        notificationManager->showNotification("❌ Память пуста, невозможно добавить ошибки");
        return;
    }

    // Собираем список ячеек без ошибок
    std::vector<int> availableCells;
    for (int i = 0; i < memory.size(); ++i)
    {
        if (memory.getFaultsAt(i).empty())
        {
            availableCells.push_back(i);
        }
    }

    if (availableCells.empty())
    {
        notificationManager->showNotification("❌ Все ячейки уже имеют ошибки");
        return;
    }

    // Генерируем ошибки в зависимости от размера памяти
    // 5-10% от размера памяти
    int minCount = std::max(1, memory.size() / 20);        // ~5%
    int maxCount = std::max(minCount + 1, memory.size() / 10); // ~10%
    int targetCount = minCount + (rand() % (maxCount - minCount + 1));

    // Ограничиваем количество доступными ячейками
    targetCount = std::min(targetCount, static_cast<int>(availableCells.size()));

    int count = 0;

    // Перемешиваем доступные ячейки для случайного выбора
    std::random_shuffle(availableCells.begin(), availableCells.end());

    for (int i = 0; i < targetCount && i < static_cast<int>(availableCells.size()); ++i)
    {
        int addr = availableCells[i];

        // Генерируем случайный тип ошибки
        FaultType faultType = static_cast<FaultType>(rand() % 14);
        int aux = -1;

        // Для ошибок, требующих вспомогательный адрес
        if (faultType == FaultType::CF_INVERT ||
            faultType == FaultType::CF_FORCE0 ||
            faultType == FaultType::CF_FORCE1 ||
            faultType == FaultType::CF_IDEM ||
            faultType == FaultType::ADF_ALIAS ||
            faultType == FaultType::ADF_MIRROR ||
            faultType == FaultType::WDF_FLIP)
        {
            // Выбираем случайный адрес для жертвы (может совпадать с агрессором)
            aux = rand() % memory.size();
        }

        memory.addFault(Fault{faultType, addr, aux});
        count++;
    }

    refreshMemoryGrid();

    // Правильное склонение слова "ошибка"
    QString errorWord;
    int lastDigit = count % 10;
    int lastTwoDigits = count % 100;

    if (lastTwoDigits >= 11 && lastTwoDigits <= 19) {
        errorWord = "ошибок";  // 11-19 ошибок
    } else if (lastDigit == 1) {
        errorWord = "ошибка";  // 1, 21, 31... ошибка
    } else if (lastDigit >= 2 && lastDigit <= 4) {
        errorWord = "ошибки";  // 2-4, 22-24... ошибки
    } else {
        errorWord = "ошибок";  // 0, 5-9, 10, 20... ошибок
    }

    QString message = QString("Сгенерировано %1 %2 (%3% от размера)")
                          .arg(count)
                          .arg(errorWord)
                          .arg(count * 100 / memory.size());
    notificationManager->showNotification(message);
}


