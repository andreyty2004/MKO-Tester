#include "tmk_utils.h"

QString ToBinaryString(unsigned short num)
{
    QString result;

    for (int i = 15; i >= 0; --i) {
        result += (num >> i) & 1 ? '1' : '0';
        if (i % 4 == 0 && i != 0)
        {
            result += ' ';
        }
    }
    return result;
}

QString ToBinaryString(unsigned long num)
{
    QString result;

    for (int i = 31; i >= 0; --i) {
        result += (num >> i) & 1 ? '1' : '0';
        if (i % 4 == 0 && i != 0)
        {
            result += ' ';
        }
    }
    return result;
}

QString ToBinaryCW(unsigned short num)
{
    QString binaryCW = ToBinaryString(num);

    binaryCW.remove(' ');

    binaryCW.insert(11,' ');
    binaryCW.insert(7,' ');
    binaryCW.insert(6, ' ');
    binaryCW.insert(5, ' ');

    return binaryCW;
}

QString ToBinaryAW(unsigned short num)
{
    QString binaryAW = ToBinaryString(num);
    binaryAW.remove(' ');

    binaryAW.insert(5,' ');
    binaryAW.insert(6,' ');
    binaryAW.insert(7,' ');
    binaryAW.insert(8,' ');
    binaryAW.insert(8,' ');
    binaryAW.insert(11, ' ');
    binaryAW.insert(12, ' ');
    binaryAW.insert(13, ' ');
    binaryAW.insert(14, ' ');
    binaryAW.insert(15, ' ');

    return binaryAW;
}
