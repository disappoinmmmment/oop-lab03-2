#pragma once

#include <QObject>
#include <QSettings>
#include <array>

class NumbersModel : public QObject
{
    Q_OBJECT

public:
    enum class Number { A, B, C };
    using Values = std::array<int, 3>;

    explicit NumbersModel(QObject *parent = nullptr);

    static constexpr int minimum() { return 0; }
    static constexpr int maximum() { return 100; }

    Values values() const { return m_values; }
    int value(Number number) const;
    void restore();
    void setValue(Number number, int value);

signals:
    void changed();

private:
    Values m_values{20, 50, 80};
    QSettings m_settings;
    bool m_restored = false;
};
