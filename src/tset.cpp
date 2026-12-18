// ННГУ, ВМК, Курс "Методы программирования-2", С++, ООП
//
// tset.cpp - Copyright (c) Гергель В.П. 04.10.2001
//   Переработано для Microsoft Visual Studio 2008 Сысоевым А.В. (19.04.2015)
//
// Множество - реализация через битовые поля

#include "tset.h"

TSet::TSet(int mp) : MaxPower(mp), BitField(mp)
{
}

TSet::TSet(const TSet &s) : MaxPower(s.MaxPower), BitField(s.BitField)
{
}

TSet::TSet(const TBitField &bf) : MaxPower(bf.GetLength()), BitField(bf)
{
}

TSet::operator TBitField()
{
    return BitField;
}

int TSet::GetMaxPower() const
{
    return MaxPower;
}

int TSet::IsMember(const int Elem) const
{
    return BitField.GetBit(Elem);
}

void TSet::InsElem(const int Elem)
{
    BitField.SetBit(Elem);
}

void TSet::DelElem(const int Elem)
{
    BitField.ClrBit(Elem);
}

TSet& TSet::operator=(const TSet &s)
{
    BitField = s.BitField;
    MaxPower = s.MaxPower;
    return *this;
}

int TSet::operator==(const TSet &s) const
{
    return BitField == s.BitField;
}

int TSet::operator!=(const TSet &s) const
{
    return !(*this == s);
}

TSet TSet::operator+(const TSet &s)
{
    return TSet(BitField | s.BitField);
}

TSet TSet::operator+(const int Elem)
{
    TSet result(*this);
    result.InsElem(Elem);
    return result;
}

TSet TSet::operator-(const int Elem)
{
    TSet result(*this);
    result.DelElem(Elem);
    return result;
}

TSet TSet::operator*(const TSet &s)
{
    return TSet(BitField & s.BitField);
}

TSet TSet::operator~()
{
    return TSet(~BitField);
}

std::istream &operator>>(std::istream &istr, TSet &s)
{
    // Сначала количество элементов, затем их номера.
    int count;
    if (!(istr >> count))
        return istr;
    if (count < 0 || count > s.MaxPower)
    {
        istr.setstate(std::ios::failbit);
        return istr;
    }

    TSet result(s.MaxPower);
    for (int i = 0; i < count; ++i)
    {
        int element;
        if (!(istr >> element))
            return istr;
        if (element < 0 || element >= s.MaxPower)
        {
            istr.setstate(std::ios::failbit);
            return istr;
        }
        result.InsElem(element);
    }
    s = result;
    return istr;
}

std::ostream &operator<<(std::ostream &ostr, const TSet &s)
{
    ostr << '{';
    bool first = true;
    for (int i = 0; i < s.MaxPower; ++i)
        if (s.IsMember(i))
        {
            if (!first)
                ostr << ", ";
            ostr << i;
            first = false;
        }
    return ostr << '}';
}
