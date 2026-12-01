#pragma once

#include "numbersmodel.h"

#include <QWidget>
#include <array>

class QLineEdit;
class QSpinBox;
class QSlider;
class QLabel;

class NumbersWindow : public QWidget
{
public:
    explicit NumbersWindow(NumbersModel &model, QWidget *parent = nullptr);

private:
    struct Row {
        QLineEdit *text;
        QSpinBox *spin;
        QSlider *slider;
    };

    void refresh();

    NumbersModel &m_model;
    std::array<Row, 3> m_rows;
    QLabel *m_counter;
    int m_refreshes = 0;
};
