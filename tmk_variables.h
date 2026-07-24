#ifndef TMK_VARIABLES_H
#define TMK_VARIABLES_H

// параметры ТМК
#define MAX_DATA_WORDS      32
#define DEFAULT_RT_ADDRESS  21
#define DEFAULT_SUBADDRESS  3
#define DEFAULT_DATA_SIZE   2

// коды цветов для сообщений
#define WHITE   7
#define GRAY    8
#define GREEN   10
#define RED     12
#define BLACK   0

// маски для слово результата обмена
#define S_ERAO_MASK 0x01
#define S_MEO_MASK  0x02
#define S_IB_MASK   0x04
#define S_TO_MASK   0x08
#define S_EM_MASK   0x10
#define S_EBC_MASK  0x20
#define S_ELN_MASK  0x80

// маски для ответного слова
#define ERROR_MASK  0x0400
#define HBIT_MASK   0x0200
#define SREQ_MASK   0x0100
#define NULL_MASK   0x00E0
#define BRCST_MASK  0x0010
#define BUSY_MASK   0x0008
#define SSFL_MASK   0x0004
#define DNBA_MASK   0x0002
#define RTFL_MASK   0x0001

#endif // TMK_VARIABLES_H
