#define BLYNK_TEMPLATE_ID "TMPL2vssFoUW8"
#define BLYNK_TEMPLATE_NAME "Pastillero"
#define BLYNK_AUTH_TOKEN "YOUR_BLYNK_AUTH_TOKEN"
#define BLYNK_PRINT Serial

#include <Arduino.h>
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <Preferences.h>
#include <ESP32Servo.h>
#include <Wire.h>
#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Cexp.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

const char WIFI_SSID[] = "YOUR_WIFI_SSID";
const char WIFI_PASSWORD[] = "YOUR_WIFI_PASSWORD";

constexpr int PIN_ROJO = 16;
constexpr int PIN_AMARILLO = 17;
constexpr int PIN_VERDE = 18;
constexpr int PIN_BOTON = 32;
constexpr int PIN_BUZZER = 13;
constexpr int CANAL_BUZZER = 15;

constexpr int PIN_SERVO[] = {25, 26, 27};
constexpr int ANGULO_CERRADO[] = {0, 0, 0};
constexpr int ANGULO_ABIERTO[] = {90, 90, 90};

constexpr unsigned long ABIERTO_MS = 1500;
constexpr unsigned long PAUSA_CIERRE_MS = 700;
constexpr unsigned long RECONEXION_MS = 3000;
constexpr unsigned long REVISION_MS = 500;

constexpr int RUTINAS_ANTERIORES = 14;
constexpr int TOTAL_RUTINAS = 21;

const char* const DIAS[] = {
  "Lunes", "Martes", "Miercoles", "Jueves",
  "Viernes", "Sabado", "Domingo"
};

// Valores internos: conserva las claves de Manana y Noche.
constexpr int MANANA = 0;
constexpr int NOCHE = 1;
constexpr int TARDE = 2;

struct Rutina {
  int hora;
  int minuto;
  int cantidad[3];
};

enum Estado : uint8_t {
  ESPERA, SIRVIENDO, LISTO, INTERRUMPIDO, PUEDE_REPETIR, ERROR_MEMORIA
};

enum FaseServo : uint8_t {
  BUSCAR_COMPARTIMENTO, SERVO_ABIERTO, ESPERAR_CIERRE
};

struct RegistroAnterior {
  uint32_t version;
  uint32_t ultimaFecha[RUTINAS_ANTERIORES];
  uint32_t fechaActiva;
  uint8_t indiceActivo;
  uint8_t cantidad[3];
  uint8_t pendiente;
};

struct Registro {
  uint32_t version;
  uint32_t ultimaFecha[TOTAL_RUTINAS];
  uint32_t fechaActiva;
  uint8_t indiceActivo;
  uint8_t cantidad[3];
  uint8_t pendiente;  // 0 = ninguna, 1 = preparando, 2 = lista.
};

bool leerRutina(int indice, Rutina& rutina);
bool guardarRegistro(const Registro& nuevo);
void cambiarEstado(Estado nuevo);
void comenzarSecuencia();
void confirmarConBoton();

constexpr uint32_t VERSION_ANTERIOR = 0x50415331;
constexpr uint32_t VERSION_REGISTRO = 0x50415332;
const char* const CLAVE_REGISTRO = "ejecucion";

Preferences memoria;
Servo servos[3];
hd44780_I2Cexp lcd;

Registro registro = {};
Estado estado = ESPERA;
FaseServo fase = BUSCAR_COMPARTIMENTO;

bool memoriaLista = false;
bool relojListo = false;
bool lcdListo = false;
bool buzzerListo = false;
bool buzzerEncendido = false;
bool servosListos = true;
bool avisoPendiente = false;
bool pruebaBuzzer = false;

unsigned long inicioPruebaBuzzer = 0;
unsigned long inicioAlarma = 0;
unsigned long ultimoIntento = 0;
unsigned long ultimaRevision = 0;
unsigned long inicioFase = 0;

int compartimento = 0;
int restantes[3] = {};

bool botonCrudo = HIGH;
bool botonEstable = HIGH;
bool botonArmado = false;
unsigned long cambioBoton = 0;

int dia = -1;
int turno = -1;
long horaSegundos = -1;
int cantidades[3] = {};
bool editorListo = false;

const char* nombreTurno(int valor) {
  switch (valor) {
    case MANANA: return "Manana";
    case TARDE:  return "Tarde";
    case NOCHE:  return "Noche";
    default:    return "Desconocido";
  }
}

int indiceRutina(int diaRutina, int turnoRutina) {
  // Manana y Noche quedan en t0 a t13. Tarde usa t14 a t20.
  return turnoRutina == TARDE
    ? RUTINAS_ANTERIORES + diaRutina
    : diaRutina * 2 + turnoRutina;
}

int diaDeIndice(int indice) {
  return indice >= RUTINAS_ANTERIORES
    ? indice - RUTINAS_ANTERIORES : indice / 2;
}

int turnoDeIndice(int indice) {
  return indice >= RUTINAS_ANTERIORES ? TARDE : indice % 2;
}

bool leerRelojLocal(struct tm& local) {
  time_t ahora = time(nullptr);
  return localtime_r(&ahora, &local) != nullptr &&
         local.tm_year + 1900 >= 2025;
}

int diaDelReloj(const struct tm& local) {
  return (local.tm_wday + 6) % 7;
}

uint32_t fechaDelReloj(const struct tm& local) {
  return (local.tm_year + 1900) * 10000UL +
         (local.tm_mon + 1) * 100UL + local.tm_mday;
}

void escribirLCD(const char* primera, const char* segunda) {
  if (!lcdListo) return;

  char linea[17];
  snprintf(linea, sizeof(linea), "%-16.16s", primera);
  lcd.setCursor(0, 0);
  lcd.print(linea);

  snprintf(linea, sizeof(linea), "%-16.16s", segunda);
  lcd.setCursor(0, 1);
  lcd.print(linea);
}

const char* textoEstado() {
  switch (estado) {
    case ESPERA: return relojListo ? "En espera" : "Sincronizando hora";
    case SIRVIENDO: return "Preparando";
    case LISTO: return "Listo para retirar";
    case INTERRUMPIDO: return "Interrumpido: vacia la bandeja";
    case PUEDE_REPETIR: return "Bandeja confirmada: pulsa Repetir turno";
    case ERROR_MEMORIA: return "Error de memoria: dispensacion bloqueada";
  }
  return "";
}

void publicarEstado() {
  if (Blynk.connected()) Blynk.virtualWrite(V1, textoEstado());
}

void actualizarPantalla() {
  digitalWrite(PIN_ROJO, estado == ESPERA || estado == ERROR_MEMORIA);
  digitalWrite(PIN_AMARILLO, estado == SIRVIENDO ||
              estado == INTERRUMPIDO || estado == PUEDE_REPETIR);
  digitalWrite(PIN_VERDE, estado == LISTO);

  switch (estado) {
    case ESPERA:
      escribirLCD("Pastillero", relojListo ? "En espera" : "Esperando hora");
      break;
    case SIRVIENDO:     escribirLCD("Preparando", "Espere..."); break;
    case LISTO:        escribirLCD("Listo: retire", "Pulse al retirar"); break;
    case INTERRUMPIDO: escribirLCD("Vaciar bandeja", "Pulse al terminar"); break;
    case PUEDE_REPETIR: escribirLCD("Bandeja vacia", "Repetir en Blynk"); break;
    case ERROR_MEMORIA: escribirLCD("Error de memoria", "Servido bloqueado"); break;
  }
}

void cambiarEstado(Estado nuevo) {
  estado = nuevo;
  if (nuevo == LISTO) inicioAlarma = millis();
  actualizarPantalla();
  publicarEstado();
  Serial.println(textoEstado());
}

bool guardarRegistro(const Registro& nuevo) {
  if (!memoriaLista ||
      memoria.putBytes(CLAVE_REGISTRO, &nuevo, sizeof(nuevo)) != sizeof(nuevo)) {
    return false;
  }

  registro = nuevo;
  return true;
}

bool cargarRegistro() {
  if (!memoriaLista) return false;

  if (!memoria.isKey(CLAVE_REGISTRO)) {
    Registro nuevo = {};
    nuevo.version = VERSION_REGISTRO;
    return guardarRegistro(nuevo);
  }

  const size_t longitud = memoria.getBytesLength(CLAVE_REGISTRO);
  const bool migrar = longitud == sizeof(RegistroAnterior);

  if (migrar) {
    RegistroAnterior anterior = {};
    if (memoria.getBytes(CLAVE_REGISTRO, &anterior, sizeof(anterior)) !=
          sizeof(anterior) ||
        anterior.version != VERSION_ANTERIOR ||
        (anterior.pendiente != 0 &&
         anterior.indiceActivo >= RUTINAS_ANTERIORES)) {
      return false;
    }

    registro = {};
    registro.version = VERSION_REGISTRO;
    registro.fechaActiva = anterior.fechaActiva;
    registro.indiceActivo = anterior.indiceActivo;
    registro.pendiente = anterior.pendiente;

    for (int i = 0; i < RUTINAS_ANTERIORES; ++i) {
      registro.ultimaFecha[i] = anterior.ultimaFecha[i];
    }
    for (int i = 0; i < 3; ++i) {
      registro.cantidad[i] = anterior.cantidad[i];
    }
  } else if (longitud != sizeof(registro) ||
             memoria.getBytes(CLAVE_REGISTRO, &registro, sizeof(registro)) !=
               sizeof(registro)) {
    return false;
  }

  if (registro.version != VERSION_REGISTRO || registro.pendiente > 2) {
    return false;
  }

  if (registro.pendiente != 0) {
    if (registro.indiceActivo >= TOTAL_RUTINAS ||
        registro.fechaActiva < 20250101UL ||
        registro.ultimaFecha[registro.indiceActivo] != registro.fechaActiva) {
      return false;
    }

    int total = 0;
    for (int i = 0; i < 3; ++i) {
      if (registro.cantidad[i] > 3) return false;
      total += registro.cantidad[i];
    }
    if (total == 0) return false;
  }

  if (migrar) {
    if (!guardarRegistro(registro)) return false;
    Serial.println("Historial anterior conservado. Turno Tarde habilitado.");
  }

  return true;
}

bool leerRutina(int indice, Rutina& rutina) {
  if (!memoriaLista || indice < 0 || indice >= TOTAL_RUTINAS) return false;

  char clave[8];
  snprintf(clave, sizeof(clave), "t%d", indice);
  if (!memoria.isKey(clave)) return false;

  String guardada = memoria.getString(clave, "");
  int leidos = 0;

  if (sscanf(guardada.c_str(), "%2d:%2d | %d,%d,%d%n",
             &rutina.hora, &rutina.minuto,
             &rutina.cantidad[0], &rutina.cantidad[1], &rutina.cantidad[2],
             &leidos) != 5 ||
      leidos != static_cast<int>(guardada.length()) ||
      rutina.hora < 0 || rutina.hora > 23 ||
      rutina.minuto < 0 || rutina.minuto > 59) {
    return false;
  }

  for (int i = 0; i < 3; ++i) {
    if (rutina.cantidad[i] < 0 || rutina.cantidad[i] > 3) return false;
  }
  return true;
}

void informarEditor(const char* mensaje) {
  Serial.println(mensaje);
  if (Blynk.connected()) Blynk.virtualWrite(V3, mensaje);
}

bool seleccionValida() {
  return dia >= 0 && dia < 7 && turno >= 0 && turno < 3;
}

void cargarSeleccion() {
  editorListo = false;
  if (!seleccionValida() || !memoriaLista) return;

  Rutina rutina = {};
  char mensaje[96];

  if (leerRutina(indiceRutina(dia, turno), rutina)) {
    horaSegundos = rutina.hora * 3600L + rutina.minuto * 60L;
    for (int i = 0; i < 3; ++i) cantidades[i] = rutina.cantidad[i];

    snprintf(mensaje, sizeof(mensaje), "%s %s: %02d:%02d | %d,%d,%d",
             DIAS[dia], nombreTurno(turno), rutina.hora, rutina.minuto,
             cantidades[0], cantidades[1], cantidades[2]);
  } else {
    horaSegundos = -1;
    cantidades[0] = cantidades[1] = cantidades[2] = 0;

    snprintf(mensaje, sizeof(mensaje), "%s %s: sin rutina. Elige la hora.",
             DIAS[dia], nombreTurno(turno));
  }

  char valorHora[8];
  snprintf(valorHora, sizeof(valorHora), "%ld",
           horaSegundos >= 0 ? horaSegundos : 0L);

  Blynk.virtualWrite(V7, valorHora);
  Blynk.virtualWrite(V8, cantidades[0]);
  Blynk.virtualWrite(V9, cantidades[1]);
  Blynk.virtualWrite(V10, cantidades[2]);
  informarEditor(mensaje);
  editorListo = true;
}

BLYNK_WRITE(V5) {
  int nuevo = param.asInt();
  if (nuevo == dia && editorListo) return;
  dia = nuevo;
  cargarSeleccion();
}

BLYNK_WRITE(V6) {
  const int posicion = param.asInt();
  if (posicion < 0 || posicion > 2) return;

  // Orden obligatorio del Menu Blynk: Manana, Tarde, Noche.
  const int mapaTurnos[] = {MANANA, TARDE, NOCHE};
  const int nuevo = mapaTurnos[posicion];

  if (nuevo == turno && editorListo) return;
  turno = nuevo;
  cargarSeleccion();
}

BLYNK_WRITE(V7) {
  if (!editorListo) return;

  const char* texto = param.asStr();
  if (texto == nullptr) {
    horaSegundos = -1;
    return;
  }

  char* fin = nullptr;
  long valor = strtol(texto, &fin, 10);
  horaSegundos = (fin != texto && *fin == '\0' &&
                  valor >= 0 && valor < 86400 && valor % 60 == 0)
                   ? valor : -1;
}

BLYNK_WRITE(V8)  { if (editorListo) cantidades[0] = param.asInt(); }
BLYNK_WRITE(V9)  { if (editorListo) cantidades[1] = param.asInt(); }
BLYNK_WRITE(V10) { if (editorListo) cantidades[2] = param.asInt(); }

BLYNK_WRITE(V11) {
  if (param.asInt() != 1) return;

  if (estado == ERROR_MEMORIA) {
    informarEditor("No se guardo: error de memoria.");
    return;
  }

  if (!editorListo || !seleccionValida() || !memoriaLista ||
      horaSegundos < 0) {
    informarEditor("No se guardo: revisa la seleccion y confirma la hora.");
    return;
  }

  for (int i = 0; i < 3; ++i) {
    if (cantidades[i] < 0 || cantidades[i] > 3) {
      informarEditor("No se guardo: cantidades fuera de rango (0 a 3).");
      return;
    }
  }

  const int indice = indiceRutina(dia, turno);
  const int nuevaHora = horaSegundos / 3600;
  const int nuevoMinuto = (horaSegundos % 3600) / 60;
  const bool desactivada = cantidades[0] + cantidades[1] + cantidades[2] == 0;

  Rutina anterior = {};
  const bool existia = leerRutina(indice, anterior);
  const bool cambioHora = existia &&
    (anterior.hora != nuevaHora || anterior.minuto != nuevoMinuto);

  struct tm local = {};
  bool habilitarOtraTanda = false;

  if (leerRelojLocal(local)) {
    const int minutoActual = local.tm_hour * 60 + local.tm_min;
    const int minutoNuevo = nuevaHora * 60 + nuevoMinuto;

    if (dia == diaDelReloj(local) && cambioHora && !desactivada) {
      if (minutoNuevo <= minutoActual) {
        informarEditor("No se guardo: elige una hora futura para hoy.");
        return;
      }

      if (registro.ultimaFecha[indice] == fechaDelReloj(local)) {
        if (estado != ESPERA || registro.pendiente != 0) {
          informarEditor("No se guardo: resuelve primero la tanda pendiente.");
          return;
        }
        habilitarOtraTanda = true;
      }
    }
  }

  char clave[8];
  char valor[24];
  snprintf(clave, sizeof(clave), "t%d", indice);
  snprintf(valor, sizeof(valor), "%02d:%02d | %d,%d,%d",
           nuevaHora, nuevoMinuto,
           cantidades[0], cantidades[1], cantidades[2]);

  if (memoria.putString(clave, valor) == 0) {
    informarEditor("Error al guardar la rutina.");
    return;
  }

  if (habilitarOtraTanda) {
    Registro nuevo = registro;
    nuevo.ultimaFecha[indice] = 0;

    if (!guardarRegistro(nuevo)) {
      informarEditor("Horario guardado, pero no se habilito otra tanda hoy.");
      cambiarEstado(ERROR_MEMORIA);
      return;
    }

    Serial.println("Turno habilitado otra vez por cambio de hora.");
  }

  char mensaje[96];
  snprintf(mensaje, sizeof(mensaje), "Guardada: %s %s | %s",
           DIAS[dia], nombreTurno(turno), valor);
  informarEditor(mensaje);
}

BLYNK_WRITE(V0) {
  if (param.asInt() == 1 && estado == ESPERA) {
    pruebaBuzzer = true;
    inicioPruebaBuzzer = millis();
  }
}

BLYNK_WRITE(V12) {
  if (param.asInt() != 1) return;

  if (estado != PUEDE_REPETIR || registro.pendiente != 1) {
    Serial.println("Repetir rechazado: confirma primero con el boton fisico.");
    publicarEstado();
    return;
  }

  if (!servosListos) {
    Serial.println("Repetir rechazado: revisa los servos.");
    return;
  }

  comenzarSecuencia();
}

BLYNK_CONNECTED() {
  Serial.println("Pastillero conectado a Blynk.");
  editorListo = false;
  dia = turno = -1;
  publicarEstado();
  Blynk.syncVirtual(V5, V6);
}

void comenzarSecuencia() {
  for (int i = 0; i < 3; ++i) restantes[i] = registro.cantidad[i];

  compartimento = 0;
  fase = BUSCAR_COMPARTIMENTO;
  pruebaBuzzer = false;

  Serial.printf("Preparando %s %s | %u,%u,%u\n",
                DIAS[diaDeIndice(registro.indiceActivo)],
                nombreTurno(turnoDeIndice(registro.indiceActivo)),
                static_cast<unsigned>(registro.cantidad[0]),
                static_cast<unsigned>(registro.cantidad[1]),
                static_cast<unsigned>(registro.cantidad[2]));
  cambiarEstado(SIRVIENDO);
}

void revisarHorario() {
  unsigned long ahoraMs = millis();
  if (ahoraMs - ultimaRevision < REVISION_MS) return;
  ultimaRevision = ahoraMs;

  struct tm local = {};
  if (!leerRelojLocal(local)) return;

  const int diaSemana = diaDelReloj(local);
  const uint32_t fecha = fechaDelReloj(local);

  if (!relojListo) {
    relojListo = true;
    Serial.printf("Reloj listo (Puerto Rico): %s %02d:%02d:%02d\n",
                  DIAS[diaSemana], local.tm_hour, local.tm_min, local.tm_sec);
    actualizarPantalla();
    publicarEstado();
  }

  if (estado != ESPERA || !memoriaLista || !servosListos) return;

  const int orden[] = {MANANA, TARDE, NOCHE};

  for (int t : orden) {
    const int indice = indiceRutina(diaSemana, t);
    if (registro.ultimaFecha[indice] >= fecha) continue;

    Rutina rutina = {};
    if (!leerRutina(indice, rutina) ||
        rutina.hora != local.tm_hour ||
        rutina.minuto != local.tm_min ||
        rutina.cantidad[0] + rutina.cantidad[1] + rutina.cantidad[2] == 0) {
      continue;
    }

    Registro nuevo = registro;
    nuevo.ultimaFecha[indice] = fecha;
    nuevo.fechaActiva = fecha;
    nuevo.indiceActivo = indice;
    nuevo.pendiente = 1;
    for (int i = 0; i < 3; ++i) nuevo.cantidad[i] = rutina.cantidad[i];

    if (!guardarRegistro(nuevo)) {
      cambiarEstado(ERROR_MEMORIA);
      return;
    }

    comenzarSecuencia();
    return;
  }
}

void avanzarServos(unsigned long ahora) {
  if (estado != SIRVIENDO) return;

  if (fase == SERVO_ABIERTO) {
    if (ahora - inicioFase >= ABIERTO_MS) {
      servos[compartimento].write(ANGULO_CERRADO[compartimento]);
      inicioFase = ahora;
      fase = ESPERAR_CIERRE;
    }
    return;
  }

  if (fase == ESPERAR_CIERRE) {
    if (ahora - inicioFase < PAUSA_CIERRE_MS) return;
    --restantes[compartimento];
    fase = BUSCAR_COMPARTIMENTO;
  }

  while (compartimento < 3 && restantes[compartimento] == 0) {
    ++compartimento;
  }

  if (compartimento < 3) {
    Serial.printf("Ciclo de servo: compartimento %d\n", compartimento + 1);
    servos[compartimento].write(ANGULO_ABIERTO[compartimento]);
    inicioFase = millis();
    fase = SERVO_ABIERTO;
    return;
  }

  Registro nuevo = registro;
  nuevo.pendiente = 2;

  if (!guardarRegistro(nuevo)) {
    cambiarEstado(ERROR_MEMORIA);
    return;
  }

  avisoPendiente = true;
  cambiarEstado(LISTO);
}

void confirmarConBoton() {
  if (estado == INTERRUMPIDO) {
    cambiarEstado(PUEDE_REPETIR);
    return;
  }

  if (estado != LISTO) return;

  Registro nuevo = registro;
  nuevo.pendiente = 0;
  nuevo.fechaActiva = 0;
  nuevo.indiceActivo = 0;
  for (int i = 0; i < 3; ++i) nuevo.cantidad[i] = 0;

  if (!guardarRegistro(nuevo)) {
    cambiarEstado(ERROR_MEMORIA);
    return;
  }

  avisoPendiente = false;
  Serial.println("Retiro confirmado con el boton fisico.");
  cambiarEstado(ESPERA);
}

void revisarBoton(unsigned long ahora) {
  const bool lectura = digitalRead(PIN_BOTON);

  if (lectura != botonCrudo) {
    botonCrudo = lectura;
    cambioBoton = ahora;
  }

  if (ahora - cambioBoton < 35UL) return;

  if (lectura == HIGH) botonArmado = true;

  if (lectura != botonEstable) {
    botonEstable = lectura;
    if (botonEstable == LOW && botonArmado) confirmarConBoton();
  }
}

void actualizarBuzzer(unsigned long ahora) {
  if (pruebaBuzzer && ahora - inicioPruebaBuzzer >= 500UL) {
    pruebaBuzzer = false;
  }

  const bool sonar = estado == LISTO
    ? ((ahora - inicioAlarma) / 500UL) % 2 == 0
    : estado == ESPERA && pruebaBuzzer;

  if (buzzerListo && sonar != buzzerEncendido) {
    ledcWrite(PIN_BUZZER, sonar ? 512 : 0);
    buzzerEncendido = sonar;
  }
}

void enviarAvisoSiProcede() {
  if (!avisoPendiente || estado != LISTO || !Blynk.connected()) return;

  char mensaje[96];
  snprintf(mensaje, sizeof(mensaje), "%s %s: tanda lista para retirar.",
           DIAS[diaDeIndice(registro.indiceActivo)],
           nombreTurno(turnoDeIndice(registro.indiceActivo)));

  Blynk.logEvent("recordatorio_pastilla", mensaje);
  avisoPendiente = false;
}

void setup() {
  Serial.begin(115200);
  Serial.println("\nPASTILLERO - MANANA, TARDE Y NOCHE");

  pinMode(PIN_ROJO, OUTPUT);
  pinMode(PIN_AMARILLO, OUTPUT);
  pinMode(PIN_VERDE, OUTPUT);
  pinMode(PIN_BOTON, INPUT_PULLUP);

  botonCrudo = botonEstable = digitalRead(PIN_BOTON);
  cambioBoton = millis();

  for (int i = 0; i < 3; ++i) {
    servos[i].setPeriodHertz(50);
    servos[i].attach(PIN_SERVO[i]);

    if (servos[i].attached()) {
      servos[i].write(ANGULO_CERRADO[i]);
    } else {
      servosListos = false;
      Serial.printf("No se pudo iniciar el servo %d.\n", i + 1);
    }
  }

  buzzerListo = ledcAttachChannel(PIN_BUZZER, 1000, 10, CANAL_BUZZER);
  if (buzzerListo) ledcWrite(PIN_BUZZER, 0);

  Wire.begin(21, 22);
  lcdListo = lcd.begin(16, 2) == 0;
  if (lcdListo) lcd.backlight();

  memoriaLista = memoria.begin("rutinas", false);

  if (!cargarRegistro()) {
    cambiarEstado(ERROR_MEMORIA);
  } else if (registro.pendiente == 1) {
    cambiarEstado(INTERRUMPIDO);
  } else if (registro.pendiente == 2) {
    cambiarEstado(LISTO);
  } else {
    cambiarEstado(ESPERA);
  }

  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  configTzTime("AST4", "pool.ntp.org", "time.nist.gov");

  Blynk.config(BLYNK_AUTH_TOKEN);
  ultimoIntento = millis() - RECONEXION_MS;
}

void loop() {
  revisarBoton(millis());
  revisarHorario();
  avanzarServos(millis());
  actualizarBuzzer(millis());

  if (WiFi.status() == WL_CONNECTED) {
    if (Blynk.connected()) {
      Blynk.run();
      enviarAvisoSiProcede();
    } else if (estado != SIRVIENDO &&
               millis() - ultimoIntento >= RECONEXION_MS) {
      ultimoIntento = millis();
      Blynk.connect(500);
    }
  }
}
