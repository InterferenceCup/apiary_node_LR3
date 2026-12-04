#pragma once

// Запуск консоли по UART с командами show/save/interval/cal.
// Вызывать, когда узел бодрствует: в deep sleep UART не работает.
void console_start(void);