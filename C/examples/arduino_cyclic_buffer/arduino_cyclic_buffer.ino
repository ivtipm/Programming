// Температура с DS18B20 и кольцевой буфер.
//
// Подключение (корпус TO-92, плоской стороной к себе, ножки вниз):
//   1 (GND) -> GND
//   2 (DQ)  -> D2
//   3 (VDD) -> 5V
//   резистор 4.7 кОм между DQ и VDD
//
// Библиотеки: OneWire (Paul Stoffregen), DallasTemperature (Miles Burton).
//
// В скетче всего две функции: setup() и loop().
// Кольцевой буфер и примитивный sleep записаны прямо в loop().

#include <OneWire.h>
#include <DallasTemperature.h>

// Нужно заранее скачать библиотеки: OneWire, DallasTemperature
// Меню Tools > Manage Libraries. В поиске задать имя библиотеки, скачать одну из реализаций

const uint8_t ONE_WIRE_PIN = 2;         // номер линии данных датчика
const uint8_t RB_SIZE = 128;            // размер кольцевого буфера
const unsigned long PERIOD_MS = 1000;   // пауза между измерениями, мс

// Переменная типа OneWire, которая организует канал обмена данными с датчиком
OneWire oneWire(ONE_WIRE_PIN);
// Переменная типа DallasTemperature, которая будет декодировать данные датчика
DallasTemperature sensors(&oneWire);

// Кольцевой буфер: массив фиксированного размера и два счётчика.
float buffer[RB_SIZE];  // сами значения температуры
uint8_t head = 0;       // куда писать следующее значение
uint8_t count = 0;      // сколько значений накоплено (не больше RB_SIZE)


/// Функция настройки
void setup() {
  Serial.begin(9600);
  sensors.begin();
  sensors.setResolution(12);  // 12 бит: шаг 0.0625 C, преобразование ~750 мс
}

void loop() {
  // 1. Запросить температуру.
  //    requestTemperatures() ждёт окончания преобразования, около 750 мс.
  sensors.requestTemperatures();
  float t = sensors.getTempCByIndex(0);

  if (t == DEVICE_DISCONNECTED_C) {
    Serial.println(F("Датчик не отвечает"));
  } else {
    // 2. Записать значение в кольцевой буфер.
    buffer[head] = t;
    head = (head + 1) % RB_SIZE;  // после 7 снова 0: буфер идёт по кругу
    if (count < RB_SIZE)
      count++;                    // счётчик растёт, пока буфер не заполнится

    // 3. Напечатать буфер от самого старого значения к самому новому.
    //    Самое старое лежит по индексу (head - count) по модулю RB_SIZE,
    //    потому что после заполнения данные в массиве идут не с нуля.
    Serial.print(F("t = "));
    Serial.print(t, 2);
    Serial.print(F(" C, n = "));
    Serial.print(count);
    Serial.print(F(": "));
    for (uint8_t i = 0; i < count; i++) {
      uint8_t idx = (head + RB_SIZE - count + i) % RB_SIZE;
      Serial.print(buffer[idx], 1);
      Serial.print(' ');
    }
    Serial.println();
  }

  // 4. Примитивный sleep: крутимся в пустом цикле, пока не пройдёт PERIOD_MS.
  //    Это то же, что delay(PERIOD_MS), только видно, как он устроен.
  //    Вычитание безопасно и при переполнении millis(): unsigned
  //    считается по модулю, поэтому разность всегда верна.
  unsigned long start = millis();
  while (millis() - start < PERIOD_MS) {
    // ничего не делаем, просто ждём
  }
}
