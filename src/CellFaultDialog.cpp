#include "CellFaultDialog.h"
#include "InfoWindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QFrame>
#include <QScrollArea>

CellFaultDialog::CellFaultDialog(Memory *mem, int cellAddress, QWidget *parent)
    : QDialog(parent), memory(mem), address(cellAddress), currentType(FaultType::SAF0), infoWindow(nullptr)
{
    setWindowTitle(QString("Неисправности ячейки №%1").arg(address));
    setModal(true);
    resize(700, 550);
    setMinimumSize(600, 500);

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(12);
    mainLayout->setContentsMargins(16, 16, 16, 16);

    // === СЕКЦИЯ: Список существующих ошибок ===
    auto *listLabel = new QLabel("Текущие неисправности:");
    listLabel->setStyleSheet("font-weight: 600; font-size: 14px; color: #E0E0E0;");
    mainLayout->addWidget(listLabel);

    faultListWidget = new QListWidget();
    faultListWidget->setMinimumHeight(220);
    faultListWidget->setStyleSheet(
        "QListWidget { "
        "  background: #2B2D31; "
        "  border: 2px solid #404248; "
        "  border-radius: 8px; "
        "  padding: 5px; "
        "} "
        "QListWidget::item { "
        "  padding: 0px; "
        "  margin: 0px; "
        "  border: none; "
        "  min-height: 44px; "
        "  max-height: 44px; "
        "  background: transparent; "
        "} "
        "QListWidget::item:hover { "
        "  background: #36383F; "
        "} "
        "QListWidget::item:selected { "
        "  background: #8B5CF6; "
        "}"
        );
    mainLayout->addWidget(faultListWidget);

    // Разделитель
    auto *separator = new QFrame();
    separator->setFrameShape(QFrame::HLine);
    separator->setFrameShadow(QFrame::Sunken);
    mainLayout->addWidget(separator);

    // === СЕКЦИЯ: Добавление новой ошибки ===
    auto *addLabel = new QLabel("Добавить новую неисправность:");
    addLabel->setStyleSheet("font-weight: 600; font-size: 14px; margin-top: 8px; color: #E0E0E0;");
    mainLayout->addWidget(addLabel);

    // Тип неисправности
    auto *typeLayout = new QHBoxLayout();
    typeLayout->setSpacing(10);

    auto *typeLabel = new QLabel("Тип неисправности:");
    typeLabel->setMinimumWidth(140);
    typeLayout->addWidget(typeLabel);

    faultTypeBox = new QComboBox();
    faultTypeBox->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    faultTypeBox->addItem("SAF0", (int)FaultType::SAF0);
    faultTypeBox->addItem("SAF1", (int)FaultType::SAF1);
    faultTypeBox->addItem("TF_0to1", (int)FaultType::TF_0to1);
    faultTypeBox->addItem("TF_1to0", (int)FaultType::TF_1to0);
    faultTypeBox->addItem("CF_INVERT", (int)FaultType::CF_INVERT);
    faultTypeBox->addItem("CF_FORCE0", (int)FaultType::CF_FORCE0);
    faultTypeBox->addItem("CF_FORCE1", (int)FaultType::CF_FORCE1);
    faultTypeBox->addItem("CF_IDEM", (int)FaultType::CF_IDEM);
    faultTypeBox->addItem("ADF_ALIAS", (int)FaultType::ADF_ALIAS);
    faultTypeBox->addItem("ADF_BLOCK", (int)FaultType::ADF_BLOCK);
    faultTypeBox->addItem("ADF_MIRROR", (int)FaultType::ADF_MIRROR);
    faultTypeBox->addItem("RDF_FLIP", (int)FaultType::RDF_FLIP);
    faultTypeBox->addItem("RDF_RESET0", (int)FaultType::RDF_RESET0);
    faultTypeBox->addItem("WDF_FLIP", (int)FaultType::WDF_FLIP);
    typeLayout->addWidget(faultTypeBox, 1);

    infoBtn = new QPushButton("?");
    infoBtn->setToolTip("Информация о типе неисправности");
    infoBtn->setFixedSize(38, 38);
    infoBtn->setStyleSheet(
        "QPushButton { "
        "  background-color: #3498db; "
        "  color: #FFFFFF; "
        "  border: 2px solid #3498db; "
        "  border-radius: 19px; "
        "  font-weight: bold; "
        "  font-size: 16px; "
        "} "
        "QPushButton:hover { "
        "  background-color: #2980b9; "
        "  border: 2px solid #2980b9; "
        "} "
        "QPushButton:pressed { "
        "  background-color: #21618c; "
        "  border: 2px solid #21618c; "
        "}"
        );
    connect(infoBtn, &QPushButton::clicked, this, &CellFaultDialog::showFaultInfo);
    typeLayout->addWidget(infoBtn);

    mainLayout->addLayout(typeLayout);

    // Адрес жертвы
    auto *auxLayout = new QHBoxLayout();
    auxLayout->setSpacing(10);

    auxLabel = new QLabel("Адрес жертвы:");
    auxLabel->setMinimumWidth(140);
    auxLayout->addWidget(auxLabel);

    auxBox = new QSpinBox();
    auxBox->setRange(0, memory->size() - 1);
    auxBox->setValue(0);
    auxBox->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    auxLayout->addWidget(auxBox, 1);

    mainLayout->addLayout(auxLayout);
    mainLayout->addSpacing(8);

    // === КНОПКИ УПРАВЛЕНИЯ ===
    auto *btnLayout = new QHBoxLayout();
    btnLayout->setSpacing(12);

    addBtn = new QPushButton("Добавить ошибку");
    addBtn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    addBtn->setMinimumHeight(40);

    auto *closeBtn = new QPushButton("Закрыть");
    closeBtn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    closeBtn->setMinimumHeight(40);

    connect(addBtn, &QPushButton::clicked, this, &CellFaultDialog::onAddFaultClicked);
    connect(closeBtn, &QPushButton::clicked, this, &CellFaultDialog::close);
    connect(faultTypeBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &CellFaultDialog::onFaultTypeChanged);

    btnLayout->addWidget(addBtn);
    btnLayout->addWidget(closeBtn);
    mainLayout->addLayout(btnLayout);

    onFaultTypeChanged(0);
    refreshFaultList();
}

void CellFaultDialog::refreshFaultList()
{
    while (faultListWidget->count() > 0) {
        QListWidgetItem* item = faultListWidget->takeItem(0);
        QWidget* widget = faultListWidget->itemWidget(item);
        if (widget) {
            delete widget;
        }
        delete item;
    }

    auto faults = memory->getFaultsAt(address);

    if (faults.empty()) {
        auto* emptyItem = new QListWidgetItem("Ошибок нет");
        emptyItem->setForeground(QColor("#808080"));
        emptyItem->setFlags(Qt::ItemIsEnabled);
        faultListWidget->addItem(emptyItem);
        return;
    }

    for (size_t i = 0; i < faults.size(); ++i) {
        const Fault& f = faults[i];

        auto* itemWidget = new QWidget();
        itemWidget->setStyleSheet("background: transparent;");
        itemWidget->setFixedHeight(44);

        auto* itemLayout = new QHBoxLayout(itemWidget);
        itemLayout->setContentsMargins(10, 0, 10, 0);
        itemLayout->setSpacing(10);
        itemLayout->setAlignment(Qt::AlignVCenter);

        // Иконка
        auto* iconLabel = new QLabel();
        QPixmap iconPixmap(":/icons/img/error_red.svg");
        if (!iconPixmap.isNull()) {
            iconLabel->setPixmap(iconPixmap.scaled(18, 18, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        } else {
            iconLabel->setText("⚠");
            iconLabel->setStyleSheet("color: #ff6b6b; background: transparent;");
        }
        iconLabel->setStyleSheet("background: transparent;");
        iconLabel->setFixedSize(20, 32);
        iconLabel->setAlignment(Qt::AlignCenter);
        itemLayout->addWidget(iconLabel);

        // Текст ошибки
        auto* faultLabel = new QLabel(faultToString(f));
        faultLabel->setStyleSheet(
            "color: #ff6b6b; "
            "font-weight: 600; "
            "font-size: 13px; "
            "background: transparent;"
            );
        faultLabel->setWordWrap(false);
        faultLabel->setFixedHeight(32);
        faultLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        faultLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        itemLayout->addWidget(faultLabel);

        // Кнопка удаления
        auto* deleteBtn = new QPushButton("Удалить");
        deleteBtn->setFixedSize(80, 32);
        deleteBtn->setStyleSheet(
            "QPushButton { "
            "  background-color: #e74c3c; "
            "  color: #FFFFFF; "
            "  border: none; "
            "  border-radius: 6px; "
            "  font-weight: 600; "
            "  font-size: 12px; "
            "  padding: 0px; "
            "  margin: 0px; "
            "} "
            "QPushButton:hover { "
            "  background-color: #c0392b; "
            "} "
            "QPushButton:pressed { "
            "  background-color: #a93226; "
            "}"
            );

        Fault currentFault = f;
        connect(deleteBtn, &QPushButton::clicked, this, [this, currentFault]() {
            auto faults = memory->getFaultsAt(address);
            std::vector<Fault> newFaults;

            for (const auto& fault : faults) {
                if (!(fault.type == currentFault.type &&
                      fault.addr == currentFault.addr &&
                      fault.aux == currentFault.aux)) {
                    newFaults.push_back(fault);
                }
            }

            memory->clearFaultsAt(address);
            for (const auto& fault : newFaults) {
                memory->addFault(fault);
            }

            refreshFaultList();
        });

        itemLayout->addWidget(deleteBtn);

        auto* listItem = new QListWidgetItem();
        listItem->setSizeHint(QSize(faultListWidget->width() - 10, 44));
        faultListWidget->addItem(listItem);
        faultListWidget->setItemWidget(listItem, itemWidget);
    }
}

QString CellFaultDialog::faultToString(const Fault& f)
{
    QString result = "";

    switch (f.type)
    {
    case FaultType::SAF0: result = "SAF0"; break;
    case FaultType::SAF1: result = "SAF1"; break;
    case FaultType::TF_0to1: result = "TF_0to1"; break;
    case FaultType::TF_1to0: result = "TF_1to0"; break;
    case FaultType::CF_INVERT: result = "CF_INVERT"; break;
    case FaultType::CF_FORCE0: result = "CF_FORCE0"; break;
    case FaultType::CF_FORCE1: result = "CF_FORCE1"; break;
    case FaultType::CF_IDEM: result = "CF_IDEM"; break;
    case FaultType::ADF_ALIAS: result = "ADF_ALIAS"; break;
    case FaultType::ADF_BLOCK: result = "ADF_BLOCK"; break;
    case FaultType::ADF_MIRROR: result = "ADF_MIRROR"; break;
    case FaultType::RDF_FLIP: result = "RDF_FLIP"; break;
    case FaultType::RDF_RESET0: result = "RDF_RESET0"; break;
    case FaultType::WDF_FLIP: result = "WDF_FLIP"; break;
    default: result = "UNKNOWN"; break;
    }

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
        result += QString(" (жертва: ячейка %1)").arg(f.aux);
    }

    return result;
}

#include <QMessageBox>

#include <QMessageBox>

void CellFaultDialog::onAddFaultClicked()
{
    auto existingFaults = memory->getFaultsAt(address);

    // Проверка: не более одной ошибки на ячейку
    if (!existingFaults.empty())
    {
        QMessageBox msgBox(this);
        msgBox.setWindowTitle("Замена неисправности");
        msgBox.setIcon(QMessageBox::Question);
        msgBox.setText("Ячейка уже имеет неисправность");
        msgBox.setInformativeText("Заменить существующую неисправность на новую?");

        // Создаём кастомные кнопки с русским текстом
        QPushButton* yesBtn = msgBox.addButton("Да", QMessageBox::YesRole);
        QPushButton* cancelBtn = msgBox.addButton("Отмена", QMessageBox::RejectRole);
        msgBox.setDefaultButton(cancelBtn);

        // Стилизация окна и кнопок
        msgBox.setStyleSheet(
            "QMessageBox { "
            "  background-color: #2B2D31; "
            "  color: #E0E0E0; "
            "} "
            "QMessageBox QLabel { "
            "  color: #E0E0E0; "
            "  font-size: 13px; "
            "} "
            "QPushButton { "
            "  background-color: #5865F2; "
            "  color: #FFFFFF; "
            "  border: none; "
            "  border-radius: 6px; "
            "  padding: 10px 20px; "
            "  min-width: 90px; "
            "  max-height: 36px; "
            "  font-weight: 600; "
            "  font-size: 13px; "
            "} "
            "QPushButton:hover { "
            "  background-color: #4752C4; "
            "} "
            "QPushButton:pressed { "
            "  background-color: #3C45A5; "
            "}"
            );

        msgBox.exec();

        if (msgBox.clickedButton() == yesBtn)
        {
            // Удаляем существующие ошибки
            memory->clearFaultsAt(address);
        }
        else
        {
            return;
        }
    }

    Fault newFault = {currentType, address, auxBox->value()};
    memory->addFault(newFault);
    refreshFaultList();
}

void CellFaultDialog::onDeleteFault(int faultIndex)
{
    auto faults = memory->getFaultsAt(address);

    if (faultIndex >= 0 && faultIndex < (int)faults.size())
    {
        std::vector<Fault> newFaults;
        for (size_t i = 0; i < faults.size(); ++i)
        {
            if ((int)i != faultIndex)
            {
                newFaults.push_back(faults[i]);
            }
        }

        memory->clearFaultsAt(address);

        for (const auto& f : newFaults)
        {
            memory->addFault(f);
        }

        refreshFaultList();
    }
}

void CellFaultDialog::onFaultTypeChanged(int index)
{
    currentType = (FaultType)faultTypeBox->itemData(index).toInt();
    updateFields();
}

void CellFaultDialog::updateFields()
{
    bool needsAux = false;

    switch (currentType)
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

    auxLabel->setVisible(needsAux);
    auxBox->setVisible(needsAux);
}

void CellFaultDialog::showFaultInfo()
{
    QString faultName = faultTypeBox->currentText();
    QString description = getFaultDescription(currentType);

    if (infoWindow)
    {
        infoWindow->close();
        infoWindow->deleteLater();
    }

    infoWindow = new InfoWindow(faultName, description, this);
    infoWindow->show();
}

QString CellFaultDialog::getFaultDescription(FaultType type)
{
    switch (type)
    {
    case FaultType::SAF0:
        return "SAF0 — Stuck-At-Fault 0:\n\n"
               "Описание: Ячейка памяти всегда возвращает 0\n\n"
               "Как работает:\n"
               "Если ячейка имеет SAF0, чтение всегда возвращает застрявшее значение 0\n\n"
               "Обнаружение:\n"
               "✓ Тест Zero-One — отлично ловит эту ошибку\n"
               "✓ Тест March C- — отлично ловит эту ошибку\n\n"
               "Параметры: Только адрес ячейки";

    case FaultType::SAF1:
        return "SAF1 — Stuck-At-Fault 1:\n\n"
               "Описание: Ячейка памяти всегда возвращает 1\n\n"
               "Как работает:\n"
               "Если ячейка имеет SAF1, чтение всегда возвращает застрявшее значение 1\n\n"
               "Обнаружение:\n"
               "✓ Тест Zero-One — отлично ловит эту ошибку\n"
               "✓ Тест March C- — отлично ловит эту ошибку\n\n"
               "Параметры: Только адрес ячейки";

    case FaultType::TF_0to1:
        return "TF_0to1 — Transition Fault 0→1:\n\n"
               "Описание: Ячейка не может перейти из 0 в 1\n\n"
               "Параметры: Только адрес ячейки";

    case FaultType::TF_1to0:
        return "TF_1to0 — Transition Fault 1→0:\n\n"
               "Описание: Ячейка не может перейти из 1 в 0\n\n"
               "Параметры: Только адрес ячейки";

    case FaultType::CF_INVERT:
        return "CF_INVERT — Coupling Fault Invert:\n\n"
               "Описание: Запись в агрессор инвертирует жертву\n\n"
               "Параметры: Адрес агрессора и адрес жертвы";

    case FaultType::CF_FORCE0:
        return "CF_FORCE0 — Coupling Fault Force to 0:\n\n"
               "Описание: Запись в агрессор делает жертву 0\n\n"
               "Параметры: Адрес агрессора и адрес жертвы";

    case FaultType::CF_FORCE1:
        return "CF_FORCE1 — Coupling Fault Force to 1:\n\n"
               "Описание: Запись в агрессор делает жертву 1\n\n"
               "Параметры: Адрес агрессора и адрес жертвы";

    case FaultType::CF_IDEM:
        return "CF_IDEM — Coupling Fault Idempotent:\n\n"
               "Описание: Жертва копирует значение агрессора\n\n"
               "Параметры: Адрес агрессора и адрес жертвы";

    case FaultType::ADF_ALIAS:
        return "ADF_ALIAS — Address Decoder Fault Alias:\n\n"
               "Описание: Два адреса указывают на одну и ту же ячейку\n\n"
               "Параметры: Адрес 1 и Адрес 2";

    case FaultType::ADF_BLOCK:
        return "ADF_BLOCK — Address Decoder Fault Block:\n\n"
               "Описание: Адрес недоступен для чтения/записи\n\n"
               "Параметры: Только адрес ячейки";

    case FaultType::ADF_MIRROR:
        return "ADF_MIRROR — Address Decoder Fault Mirror:\n\n"
               "Описание: Запись в один адрес дублируется в другой\n\n"
               "Параметры: Адрес и адрес зеркала";

    case FaultType::RDF_FLIP:
        return "RDF_FLIP — Read Disturb Fault Flip:\n\n"
               "Описание: Чтение инвертирует значение ячейки\n\n"
               "Параметры: Только адрес ячейки";

    case FaultType::RDF_RESET0:
        return "RDF_RESET0 — Read Disturb Fault Reset to 0:\n\n"
               "Описание: Чтение сбрасывает значение в 0\n\n"
               "Параметры: Только адрес ячейки";

    case FaultType::WDF_FLIP:
        return "WDF_FLIP — Write Disturb Fault Flip:\n\n"
               "Описание: Запись в соседнюю ячейку инвертирует эту ячейку\n\n"
               "Параметры: Адрес агрессора и адрес жертвы";

    default:
        return "Неизвестный тип неисправности";
    }
}

CellFaultDialog::~CellFaultDialog()
{
    if (infoWindow) {
        infoWindow->close();
        delete infoWindow;
        infoWindow = nullptr;
    }
}
