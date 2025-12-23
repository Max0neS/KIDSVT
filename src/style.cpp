#ifndef STYLE_H
#define STYLE_H

#include <QString>

QString loadStyle()
{
    return R"(
        /* ===================================
           ГЛОБАЛЬНЫЕ СТИЛИ - ТЁМНАЯ ТЕМА
           =================================== */
        * {
            font-family: "Inter", "Segoe UI", sans-serif;
            font-size: 12px;
            color: #E0E0E0;
        }

        QMainWindow, QWidget {
            background: #1E1F22;
        }

        QFrame {
            background: #2B2D31;
            border-radius: 14px;
        }

        QLabel {
            font-size: 14px;
            color: #E0E0E0;
            background: transparent;
        }

        /* ===================================
           КНОПКИ (QPushButton)
           =================================== */
        QPushButton {
            background-color: #36383F;
            color: #E0E0E0;
            border-radius: 10px;
            padding: 8px 16px;
            font-size: 14px;
            font-weight: 400;
            border: 2px solid #404248;
        }

        QPushButton:hover {
            background-color: #40444B;
            border: 2px solid #8B5CF6;
            color: #A78BFA;
        }

        QPushButton:pressed {
            background-color: #8B5CF6;
            color: #FFFFFF;
            border: 2px solid #8B5CF6;
        }

        /* Специальные кнопки */
        QPushButton[text*="Добавить"] {
            background-color: #27ae60;
            color: #FFFFFF;
            border: 2px solid #27ae60;
        }

        QPushButton[text*="Добавить"]:hover {
            background-color: #2ecc71;
            border: 2px solid #2ecc71;
        }

        QPushButton[text*="Удалить"] {
            background-color: #e74c3c;
            color: #FFFFFF;
            border: 2px solid #e74c3c;
            padding: 4px 12px;
            font-size: 11px;
        }

        QPushButton[text*="Удалить"]:hover {
            background-color: #c0392b;
            border: 2px solid #c0392b;
        }

        QPushButton[text="?"] {
            background-color: #3498db;
            color: #FFFFFF;
            border: 2px solid #3498db;
            max-width: 40px;
            padding: 4px;
        }

        QPushButton[text="?"]:hover {
            background-color: #2980b9;
            border: 2px solid #2980b9;
        }

        /* ===================================
           ПОЛЯ ВВОДА (QLineEdit, QSpinBox, QComboBox)
           =================================== */
        QLineEdit, QSpinBox, QComboBox {
            background: #36383F;
            border: 2px solid #404248;
            padding: 10px;
            border-radius: 8px;
            font-size: 12px;
            color: #E0E0E0;
            selection-background-color: #8B5CF6;
            selection-color: #FFFFFF;
        }

        QLineEdit:focus, QSpinBox:focus, QComboBox:focus {
            border: 2px solid #8B5CF6;
            background: #40444B;
        }

        /* ===================================
           QSPINBOX - СТРЕЛКИ
           =================================== */
        QSpinBox::up-button {
            subcontrol-origin: border;
            subcontrol-position: top right;
            width: 24px;
            border-left: 2px solid #404248;
            border-bottom: 1px solid #2B2D31;
            background: #2B2D31;
            border-top-right-radius: 6px;
        }

        QSpinBox::up-button:hover {
            background: #40444B;
            border-left: 2px solid #8B5CF6;
        }

        QSpinBox::up-button:pressed {
            background: #8B5CF6;
        }

        QSpinBox::down-button {
            subcontrol-origin: border;
            subcontrol-position: bottom right;
            width: 24px;
            border-left: 2px solid #404248;
            border-top: 1px solid #2B2D31;
            background: #2B2D31;
            border-bottom-right-radius: 6px;
        }

        QSpinBox::down-button:hover {
            background: #40444B;
            border-left: 2px solid #8B5CF6;
        }

        QSpinBox::down-button:pressed {
            background: #8B5CF6;
        }

        /* Стрелки вверх */
        QSpinBox::up-arrow {
            image: none;
            border-left: 5px solid transparent;
            border-right: 5px solid transparent;
            border-bottom: 6px solid #A78BFA;
            width: 0px;
            height: 0px;
            margin: 2px 6px;
        }

        QSpinBox::up-arrow:hover {
            border-bottom-color: #8B5CF6;
        }

        QSpinBox::up-arrow:pressed {
            border-bottom-color: #FFFFFF;
        }

        QSpinBox::up-arrow:disabled {
            border-bottom-color: #606060;
        }

        /* Стрелки вниз */
        QSpinBox::down-arrow {
            image: none;
            border-left: 5px solid transparent;
            border-right: 5px solid transparent;
            border-top: 6px solid #A78BFA;
            width: 0px;
            height: 0px;
            margin: 2px 6px;
        }

        QSpinBox::down-arrow:hover {
            border-top-color: #8B5CF6;
        }

        QSpinBox::down-arrow:pressed {
            border-top-color: #FFFFFF;
        }

        QSpinBox::down-arrow:disabled {
            border-top-color: #606060;
        }

        /* ===================================
           QCOMBOBOX - ВЫПАДАЮЩИЙ СПИСОК
           =================================== */
        QComboBox::drop-down {
            subcontrol-origin: padding;
            subcontrol-position: top right;
            width: 30px;
            border-left: 2px solid #404248;
            border-top-right-radius: 6px;
            border-bottom-right-radius: 6px;
            background: #2B2D31;
        }

        QComboBox::drop-down:hover {
            background: #40444B;
            border-left: 2px solid #8B5CF6;
        }

        QComboBox::down-arrow {
            image: none;
            border-left: 5px solid transparent;
            border-right: 5px solid transparent;
            border-top: 6px solid #A78BFA;
            width: 0px;
            height: 0px;
            margin: 0px 8px;
        }

        QComboBox::down-arrow:hover {
            border-top-color: #8B5CF6;
        }

        QComboBox::down-arrow:on {
            border-top-color: #8B5CF6;
        }

        QComboBox QAbstractItemView {
            background: #2B2D31;
            border: 2px solid #8B5CF6;
            border-radius: 8px;
            selection-background-color: #8B5CF6;
            selection-color: #FFFFFF;
            color: #E0E0E0;
            padding: 5px;
            outline: none;
        }

        QComboBox QAbstractItemView::item {
            min-height: 30px;
            padding: 5px 10px;
            border-radius: 4px;
        }

        QComboBox QAbstractItemView::item:hover {
            background: #40444B;
        }

        QComboBox QAbstractItemView::item:selected {
            background: #8B5CF6;
            color: #FFFFFF;
        }

        /* ===================================
           SCROLLBAR - ПОЛОСА ПРОКРУТКИ
           =================================== */
        QScrollBar:vertical {
            width: 10px;
            background: #1E1F22;
            border-radius: 5px;
            margin: 0px;
        }

        QScrollBar::handle:vertical {
            background: #404248;
            border-radius: 5px;
            min-height: 20px;
        }

        QScrollBar::handle:vertical:hover {
            background: #8B5CF6;
        }

        QScrollBar::add-line:vertical,
        QScrollBar::sub-line:vertical {
            height: 0px;
        }

        QScrollBar::add-page:vertical,
        QScrollBar::sub-page:vertical {
            background: none;
        }

        QScrollBar:horizontal {
            height: 10px;
            background: #1E1F22;
            border-radius: 5px;
            margin: 0px;
        }

        QScrollBar::handle:horizontal {
            background: #404248;
            border-radius: 5px;
            min-width: 20px;
        }

        QScrollBar::handle:horizontal:hover {
            background: #8B5CF6;
        }

        QScrollBar::add-line:horizontal,
        QScrollBar::sub-line:horizontal {
            width: 0px;
        }

        QScrollBar::add-page:horizontal,
        QScrollBar::sub-page:horizontal {
            background: none;
        }

        /* ===================================
           QLISTWIDGET - СПИСОК
           =================================== */
        QListWidget {
            background: #2B2D31;
            border: 2px solid #404248;
            border-radius: 8px;
            padding: 5px;
            color: #E0E0E0;
        }

        QListWidget::item {
            padding: 8px;
            border-bottom: 1px solid #36383F;
            border-radius: 4px;
            margin: 2px;
            color: #E0E0E0;
            background: transparent;
        }

        QListWidget::item:selected {
            background: #8B5CF6;
            color: #FFFFFF;
        }

        QListWidget::item:hover {
            background: #36383F;
        }

        /* ===================================
           QDIALOG - ДИАЛОГОВЫЕ ОКНА
           =================================== */
        QDialog {
            background: #1E1F22;
        }

        QDialog QLabel {
            color: #E0E0E0;
            background: transparent;
        }

        QDialog QPushButton {
            padding: 8px 16px;
        }

        /* ===================================
           NOTIFICATION WIDGET
           =================================== */
        QWidget[objectName="NotificationWidget"] {
            background: #2B2D31;
            border: 2px solid #8B5CF6;
            border-radius: 8px;
            padding: 12px;
        }

        /* ===================================
           РАЗДЕЛИТЕЛИ
           =================================== */
        QFrame[frameShape="4"] {
            background: #404248;
            border: none;
            max-height: 2px;
        }

        QFrame[frameShape="5"] {
            background: #404248;
            border: none;
            max-width: 2px;
        }
    )";
}

#endif // STYLE_H
