#include "tset.h"
#include <stdexcept>

// Основной конструктор
TSet::TSet(int mp) : MaxPower(mp), BitField(mp)
{
}

// Конструктор копирования
TSet::TSet(const TSet& s) : MaxPower(s.MaxPower), BitField(s.BitField)
{
}

// Конструктор преобразования из битового поля
TSet::TSet(const TBitField& bf) : MaxPower(bf.GetLength()), BitField(bf)
{
}

// Преобразование в битовое поле
TSet::operator TBitField()
{
    return BitField;
}

// Максимальная мощность
int TSet::GetMaxPower(void) const
{
    return MaxPower;
}

// Проверка, есть ли элемент
int TSet::IsMember(const int Elem) const
{
    if (Elem < 0 || Elem >= MaxPower) {
        throw std::out_of_range("Element out of range");
    }
    return BitField.GetBit(Elem);
}

// Включить элемент 
void TSet::InsElem(const int Elem)
{
    if (Elem < 0 || Elem >= MaxPower) {
        throw std::out_of_range("Element out of range");
    }
    BitField.SetBit(Elem);
}

// Исключить элемент 
void TSet::DelElem(const int Elem)
{
    if (Elem < 0 || Elem >= MaxPower) {
        throw std::out_of_range("Element out of range");
    }
    BitField.ClrBit(Elem);
}

// теоретико-множественные операции

TSet& TSet::operator=(const TSet &s) // присваивание
{
    if (this == &s) {
        return *this;
    }
    MaxPower = s.MaxPower;
    BitField = s.BitField;
    return *this;
}

int TSet::operator==(const TSet &s) const // сравнение
{
    if (MaxPower != s.MaxPower) {
        return 0;
    }
    return BitField == s.BitField;
}

int TSet::operator!=(const TSet& s) const  //cравнение
{
    return !(*this == s);
}


TSet TSet::operator+(const TSet &s) // объединение множеств (берем максимальную длину из 2 множеств)
{
    int maxPower = (MaxPower > s.MaxPower) ? MaxPower : s.MaxPower;
    TSet res(maxPower);
    res.BitField = BitField | s.BitField;
    return res;
}

TSet TSet::operator+(const int Elem) // объединение с элементом (добавляем этот элемент)
{
    if (Elem < 0 || Elem >= MaxPower) {
        throw std::out_of_range("Element out of range");
    }
    TSet res(*this);
    res.InsElem(Elem);
    return res;
}

TSet TSet::operator-(const int Elem) // разность с элементом (исключаем этот элемент)
{
    if (Elem < 0 || Elem >= MaxPower) {
        throw std::out_of_range("Element out of range");
    }
    TSet res(*this);
    res.DelElem(Elem);
    return res;
}

TSet TSet::operator*(const TSet &s) // пересечение множеств
{
    int maxPower = (MaxPower > s.MaxPower) ? MaxPower : s.MaxPower;
    TSet res(maxPower);
    res.BitField = BitField & s.BitField;
    return res;
}

TSet TSet::operator~(void) // дополнение
{
    TSet res(MaxPower);
    res.BitField = ~BitField;
    return res;
}

// перегрузка ввода/вывода

istream& operator>>(istream& istr, TSet& s)
{
    int n;
    while (istr >> n) {
        s.InsElem(n);
    }
    return istr;
}

ostream& operator<<(ostream& ostr, const TSet& s)
{
    for (int i = 0; i < s.GetMaxPower(); i++) {
        if (s.IsMember(i)) {
            ostr << i << " ";
        }
    }
    return ostr;
}
