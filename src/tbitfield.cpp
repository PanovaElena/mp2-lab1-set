#include "tbitfield.h"
#include <stdexcept>

TBitField::TBitField(int len)
{
    if (len < 0) {
        throw std::invalid_argument("Length must be non-negative");
    }
    BitLen = len;
    int bitsPerElem = sizeof(TELEM) * 8;
    MemLen = (len == 0) ? 1 : (len + bitsPerElem - 1) / bitsPerElem;
    pMem = new TELEM[MemLen];
    for (int i = 0; i < MemLen; i++) {
        pMem[i] = 0;
    }
}

TBitField::TBitField(const TBitField &bf) // конструктор копирования
{
    BitLen = bf.BitLen;
    MemLen = bf.MemLen;
    pMem = new TELEM[MemLen];
    for (int i = 0; i < MemLen; i++) {
        pMem[i] = bf.pMem[i];         //каждый элемент копируем в новую память
    }
}

TBitField::~TBitField()
{
    delete[] pMem;
}

int TBitField::GetMemIndex(const int n) const // индекс Мем для бита n
{
    return n / (sizeof(TELEM) * 8);   
}

TELEM TBitField::GetMemMask(const int n) const // битовая маска для бита n
{

    return TELEM(1) << (n % (sizeof(TELEM) * 8));     // "включаем" бит под номером n справа в нужном индексе Mem
}

// доступ к битам битового поля

int TBitField::GetLength(void) const // получить длину (к-во битов)
{
    return BitLen;
}

void TBitField::SetBit(const int n) // установить бит
{
    if (n < 0 || n >= BitLen) {
        throw std::out_of_range("Bit index out of range");
    }
    pMem[GetMemIndex(n)] |= GetMemMask(n);             // "включаем" бит под номером n справа в нужном индексе Mem
}

void TBitField::ClrBit(const int n) // очистить бит
{
    if (n < 0 || n >= BitLen) {
        throw std::out_of_range("Bit index out of range");
    }
    pMem[GetMemIndex(n)] &= (~GetMemMask(n));
}

int TBitField::GetBit(const int n) const // получить значение бита
{
    if (n < 0 || n >= BitLen) {
        throw std::out_of_range("Bit index out of range");
    }
    return (pMem[GetMemIndex(n)] & GetMemMask(n)) ? 1 : 0;   //маска будет пустой или нет? (0 если "0" и 1 если не "0")
}

// битовые операции

TBitField& TBitField::operator=(const TBitField &bf) // присваивание
{
    if (this == &bf) {
        return *this;
    }
    delete[] pMem;
    BitLen = bf.BitLen;
    MemLen = bf.MemLen;
    pMem = new TELEM[MemLen];
    for (int i = 0; i < MemLen; i++) {
        pMem[i] = bf.pMem[i];
    }
    return *this;
}

int TBitField::operator==(const TBitField &bf) const // сравнение
{
    if (BitLen != bf.BitLen) {
        return 0;
    }
    for (int i = 0; i < MemLen; i++) {
        if (pMem[i] != bf.pMem[i]) {
            return 0;
        }
    }
    return 1;
}

int TBitField::operator!=(const TBitField &bf) const // сравнение    -  обратное обычному
{
    return !(*this == bf);
}

TBitField TBitField::operator|(const TBitField &bf) // операция "или"      -   берем максимальную длину, выполняем | для элементов до минимального minmem, а для оставшихся скопировать из более длинного поля
{
    int maxLen = (BitLen > bf.BitLen) ? BitLen : bf.BitLen;
    TBitField res(maxLen);
    int minMem = (MemLen < bf.MemLen) ? MemLen : bf.MemLen;
    for (int i = 0; i < minMem; i++) {
        res.pMem[i] = pMem[i] | bf.pMem[i];
    }
    if (MemLen > minMem) {
        for (int i = minMem; i < MemLen; i++) {
            res.pMem[i] = pMem[i];
        }
    }
    else {
        for (int i = minMem; i < bf.MemLen; i++) {
            res.pMem[i] = bf.pMem[i];
        }
    }
    return res;
}

TBitField TBitField::operator&(const TBitField &bf) // операция "и"    -    принцип тот же, только оставшиеся элементы обнулил конструктор
{
    int maxLen = (BitLen > bf.BitLen) ? BitLen : bf.BitLen;
    TBitField res(maxLen);
    int minMem = (MemLen < bf.MemLen) ? MemLen : bf.MemLen;
    for (int i = 0; i < minMem; i++) {
        res.pMem[i] = pMem[i] & bf.pMem[i];
    }
    return res;
}

TBitField TBitField::operator~(void) // отрицание
{
    TBitField res(BitLen);
    for (int i = 0; i < MemLen; i++) {
        res.pMem[i] = ~pMem[i];
    }
    // Замаскировать лишние биты в последнем элементе
    int bitsInLast = BitLen % (sizeof(TELEM) * 8);
    if (bitsInLast != 0) {
        res.pMem[MemLen - 1] &= (TELEM(1) << bitsInLast) - 1;    //обнулили все лишние биты
    }
    return res;
}

// ввод/вывод

istream& operator>>(istream& istr, TBitField& bf)
{
    for (int i = 0; i < bf.GetLength(); i++) {
        char c;
        istr >> c;
        if (c == '1') {
            bf.SetBit(i);
        }
        else {
            bf.ClrBit(i);
        }
    }
    return istr;
}

ostream& operator<<(ostream& ostr, const TBitField& bf)
{
    for (int i = 0; i < bf.GetLength(); i++) {
        ostr << bf.GetBit(i);
    }
    return ostr;
}
