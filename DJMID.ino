#include <Control_Surface.h> // Подключаем библиотеку

USBMIDI_Interface midi; // Затсавляем компьютер видеть ардуино как миди устройство

// Мультиплексор
CD74HC4067 mux { A2, {2, 3, 4} }; //Подключаем мультиплексор, задаём порт сигнала и адресов

// Банки (в Control Surface это отдельный класс)
Bank<2> bankL(1); //Даём начальное количество состояний и оффсет
Bank<2> bankR(1);

// Подключаем тумблеры к банкам и портам
SwitchSelector selectorL {bankL, 1}; 
SwitchSelector selectorR {bankR, 0};

// Таблицы нот (Физически ноты с правого верхнего угла)

// Левая секция
const AddressMatrix<3, 4> notesL_Layer1 = {{
  {39, 38, 37, 36}, //Пин 5
  {43, 42, 41, 40}, //Пин 6
  {47, 46, 45, 44}, //Пин 7
}};
const AddressMatrix<3, 4> notesL_Layer2 = {{
  {51, 50, 49, 48}, 
  {55, 54, 53, 52}, 
  {59, 58, 57, 56}, 
}};

// Правая секция
const AddressMatrix<3, 4> notesR_Layer1 = {{
  {63, 62, 61, 60}, 
  {67, 66, 65, 64}, 
  {71, 70, 69, 68}, 
}};
const AddressMatrix<3, 4> notesR_Layer2 = {{
  {75, 74, 73, 72}, 
  {79, 78, 77, 76}, 
  {83, 82, 81, 80}, 
}};

// Потенциометры
CCPotentiometer pots[] { // Преобразуем аналоговый вход в Midi CC
  {mux.pin(0), {MIDI_CC::General_Purpose_Controller_1, CHANNEL_1}}, // Пин с мультиплексора, общее название потенциометра для восприятия программами, миди канал. Для остальных аналогично.
  {mux.pin(1), {MIDI_CC::General_Purpose_Controller_2, CHANNEL_1}},
  {mux.pin(2), {MIDI_CC::General_Purpose_Controller_3, CHANNEL_1}},
  {mux.pin(3), {MIDI_CC::General_Purpose_Controller_4, CHANNEL_1}},
  {mux.pin(4), {MIDI_CC::General_Purpose_Controller_5, CHANNEL_1}},
  {mux.pin(5), {MIDI_CC::General_Purpose_Controller_6, CHANNEL_1}},
  {mux.pin(6), {MIDI_CC::General_Purpose_Controller_7, CHANNEL_1}},
  {mux.pin(7), {MIDI_CC::General_Purpose_Controller_8, CHANNEL_1}},
};

// Матрицы кнопок
// Левая
Bankable::ManyAddresses::NoteButtonMatrix<2, 3, 4> buttonsL { // Даём одним и тем же кнопкам с портов мультиплексора (2,3,4) разные сигналы
  bankL, // Отслеживаем изменения банка
  {7, 6, 5}, // Ряды мультиплексора
  {14, 15, A0, A1}, // Столбцы
  {notesL_Layer1, notesL_Layer2}, // Выбор между банками (Если меняется банк, смещаем на 1)
  {CHANNEL_1, CHANNEL_1}, // Миди каналы для каждого банка (один и тот же, т.к. не важно), тоже смещаем на 1.
};

// Правая
Bankable::ManyAddresses::NoteButtonMatrix<2, 3, 4> buttonsR {
  bankR, // Отслеживаем изменения банка
  {7, 6, 5}, // Ряды мультиплексора
  {8, 9, 10, 16}, // Столбцы
  {notesR_Layer1, notesR_Layer2}, // Выбор между банками
  {CHANNEL_1, CHANNEL_1}, // Миди каналы
};

void setup() {
  for (auto &pot : pots) {
    pot.invert(); // Для того, чтобы при повороте потенциометра значения росли.
  }
  // Устанавливаем вход для пинов 1 и 0 (тумблеры)
  pinMode(0, INPUT_PULLUP);
  pinMode(1, INPUT_PULLUP);
  
  Control_Surface.begin();
}

void loop() {
  Control_Surface.loop();
}