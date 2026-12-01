#include "numbersmodel.h"

#include <QVariant>
#include <algorithm>

namespace {
constexpr auto SettingsKey = "numbers";
}

NumbersModel::NumbersModel(QObject *parent) : QObject(parent)
{
}

int NumbersModel::value(Number number) const
{
    return m_values.at(static_cast<std::size_t>(number));
}

void NumbersModel::restore()
{
    if (m_restored)
        return;

    const auto saved = m_settings.value(SettingsKey).toList();
    if (saved.size() == 3) {
        Values loaded;
        bool valid = true;
        for (std::size_t i = 0; i < loaded.size(); ++i) {
            bool ok = false;
            loaded[i] = saved.at(i).toInt(&ok);
            valid = valid && ok;
        }
        // Принимаем сохранённый набор, только если он целиком корректен.
        if (valid && loaded.front() >= minimum() && loaded.back() <= maximum()
            && std::is_sorted(loaded.begin(), loaded.end())) {
            m_values = loaded;
        }
    }

    m_restored = true;
    emit changed(); // Единственное уведомление при запуске.
}

void NumbersModel::setValue(Number number, int value)
{
    value = std::clamp(value, minimum(), maximum());
    auto next = m_values;
    auto &[a, b, c] = next;

    switch (number) {
    case Number::A:
        a = value;
        b = std::max(b, a);
        c = std::max(c, b);
        break;
    case Number::B:
        b = std::clamp(value, a, c);
        break;
    case Number::C:
        c = value;
        b = std::min(b, c);
        a = std::min(a, b);
        break;
    }

    if (next == m_values)
        return;

    // Публикуем результат после пересчёта всей тройки.
    m_values = next;
    m_settings.setValue(SettingsKey, QVariantList{a, b, c});
    m_settings.sync();
    emit changed();
}
