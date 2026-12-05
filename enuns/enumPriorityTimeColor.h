// 0 - VERMELHO, 1 - LARANJA, 2 - AMARELO, 3 - VERDE, 4 -AZUL
// int sttus = static_cast<int>(Status::Cancelado);
#pragma once

//impede que o mesmo arquivo .h seja incluído mais de uma vez durante a compilação.

enum class PriorityTimeColor
{
    VERMELHO = 0,
    LARANJA = 10,
    AMARELO = 60,
    VERDE = 120,
    AZUL = 240
};
