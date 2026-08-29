// --- НАСТРОЙКА ПИНОВ ---
// Моторы (MX1508)
const int LeftA1 = 4;
const int LeftA2 = 5;
const int RightB1 = 6;
const int RightB2 = 7;

// Датчик расстояния (HC-SR04)
const int TrigPin = 10;
const int EchoPin = 11;

// Переменная для расстояния
long distanceCm = 0;

void setup() {
  // Настраиваем пины моторов как выходы
  pinMode(LeftA1, OUTPUT);
  pinMode(LeftA2, OUTPUT);
  pinMode(RightB1, OUTPUT);
  pinMode(RightB2, OUTPUT);

  // Настраиваем пины датчика
  pinMode(TrigPin, OUTPUT);
  pinMode(EchoPin, INPUT);
  
  // Запускаем монитор порта (чтобы видеть расстояние, если нужно)
  Serial.begin(9600);
}

// Функция измерения расстояния
long getDistance() {
  digitalWrite(TrigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(TrigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(TrigPin, LOW);

  long duration = pulseIn(EchoPin, HIGH);
  return duration / 29 / 2; // Перевод в сантиметры
}

void loop() {
  // 1. Считываем расстояние
  distanceCm = getDistance();
  
  // Для отладки можно открыть "Монитор порта" в Arduino IDE и видеть цифры
  // Serial.println(distanceCm); 

  // 2. ЛОГИКА РОБОТА
  
  // Если препятствие ближе 15 см (и датчик не глючит, выдавая 0)
  if (distanceCm < 15 && distanceCm != 0) {
    
    // --- РАЗВОРОТ ВПРАВО (ГУСЕНИЦЫ В РАЗНЫЕ СТОРОНЫ) ---
    // Левый мотор: ВПЕРЁД
    digitalWrite(LeftA1, HIGH);
    digitalWrite(LeftA2, LOW);
    
    // Правый мотор: НАЗАД (реверс)
    digitalWrite(RightB1, LOW);
    digitalWrite(RightB2, HIGH);
    
    delay(600); // Крутимся 0.6 секунды (подбирай время под своего робота)
    
  } 
  else {
    // --- ЕДЕМ ПРЯМО ---
    // Оба мотора вперёд
    digitalWrite(LeftA1, HIGH);
    digitalWrite(LeftA2, LOW);
    
    digitalWrite(RightB1, HIGH);
    digitalWrite(RightB2, LOW);
    
    delay(100); // Небольшая пауза для плавности
  }
}
