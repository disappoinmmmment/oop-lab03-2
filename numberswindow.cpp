#include "numberswindow.h"

#include <QDebug>
#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QSignalBlocker>
#include <QSlider>
#include <QSpinBox>

NumbersWindow::NumbersWindow(NumbersModel &model, QWidget *parent)
    : QWidget(parent), m_model(model), m_counter(new QLabel(this))
{
    setWindowTitle("ЛР 3.2 — MVC");
    resize(620, 250);

    auto *layout = new QGridLayout(this);
    layout->setContentsMargins(22, 18, 22, 18);
    layout->setHorizontalSpacing(14);
    layout->addWidget(new QLabel("Число", this), 0, 0);
    layout->addWidget(new QLabel("Ввод с клавиатуры", this), 0, 1);
    layout->addWidget(new QLabel("Счётчик", this), 0, 2);
    layout->addWidget(new QLabel("Ползунок", this), 0, 3);
    layout->setColumnStretch(3, 1);

    for (std::size_t i = 0; i < m_rows.size(); ++i) {
        const auto number = static_cast<NumbersModel::Number>(i);
        const QString label = QString(QLatin1Char("ABC"[i]));
        auto *text = new QLineEdit(this);
        auto *spin = new QSpinBox(this);
        auto *slider = new QSlider(Qt::Horizontal, this);
        m_rows[i] = {text, spin, slider};

        text->setAccessibleName(label + " — ввод");
        spin->setAccessibleName(label + " — счётчик");
        slider->setAccessibleName(label + " — ползунок");
        spin->setRange(model.minimum(), model.maximum());
        spin->setKeyboardTracking(false);
        slider->setRange(model.minimum(), model.maximum());
        slider->setTracking(false); // Применяем значение после отпускания ползунка.

        const int row = static_cast<int>(i) + 1;
        layout->addWidget(new QLabel(label, this), row, 0);
        layout->addWidget(text, row, 1);
        layout->addWidget(spin, row, 2);
        layout->addWidget(slider, row, 3);

        connect(text, &QLineEdit::editingFinished, this, [this, number, text] {
            bool ok = false;
            const int candidate = text->text().toInt(&ok);
            if (ok)
                m_model.setValue(number, candidate);

            // Модель может оставить старое значение без уведомления.
            const QString actual = QString::number(m_model.value(number));
            if (text->text() != actual)
                text->setText(actual);
        });
        connect(spin, &QSpinBox::valueChanged, this, [this, number, spin](int candidate) {
            m_model.setValue(number, candidate);
            const QSignalBlocker blocker(spin);
            spin->setValue(m_model.value(number));
        });
        connect(slider, &QSlider::valueChanged, this, [this, number, slider](int candidate) {
            m_model.setValue(number, candidate);
            const QSignalBlocker blocker(slider);
            slider->setValue(m_model.value(number));
        });
    }

    layout->addWidget(new QLabel("A ≤ B ≤ C", this), 4, 0, 1, 2);
    layout->addWidget(m_counter, 4, 2, 1, 2, Qt::AlignRight);
    connect(&m_model, &NumbersModel::changed, this, &NumbersWindow::refresh);
}

void NumbersWindow::refresh()
{
    const auto values = m_model.values();
    for (std::size_t i = 0; i < m_rows.size(); ++i) {
        const auto &[text, spin, slider] = m_rows[i];
        // При обновлении виджетов нельзя повторно изменять модель.
        const QSignalBlocker textBlocker(text);
        const QSignalBlocker spinBlocker(spin);
        const QSignalBlocker sliderBlocker(slider);
        text->setText(QString::number(values[i]));
        spin->setValue(values[i]);
        slider->setValue(values[i]);
    }
    m_counter->setText(QString("Обновлений формы: %1").arg(++m_refreshes));
    qInfo().noquote() << m_counter->text();
}
