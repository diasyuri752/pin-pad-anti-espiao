/*______Importar Bibliotecas_______*/

#include <Adafruit_GFX.h> // Biblioteca gráfica principal (textos, formas, cores)

#include <MCUFRIEND_kbv.h> // Biblioteca específica de hardware (driver da tela)

#include <TouchScreen.h> // Biblioteca de leitura do toque (touch)

/*______Fim das Bibliotecas_______*/



/*______Definir pinos do LCD (valores padrão atribuídos)_______*/

#define YP A3 // deve ser um pino analógico, use notação "An"!

#define XM A2 // deve ser um pino analógico, use notação "An"!

#define YM 9 // pode ser um pino digital

#define XP 8 // pode ser um pino digital

#define LCD_CS A3

#define LCD_CD A2

#define LCD_WR A1

#define LCD_RD A0

#define LCD_RESET A4

/*_______Fim das definições______*/



/*______Atribuir nomes às cores e à pressão (painel invertido)_______*/

#define WHITE 0x0000 // Preto -> Branco

#define YELLOW 0x001F // Azul -> Amarelo

#define CYAN 0xF800 // Vermelho -> Ciano

#define PINK 0x07E0 // Verde -> Rosa

#define RED 0x07FF // Ciano -> Vermelho

#define GREEN 0xF81F // Rosa -> Verde

#define BLUE 0xFFE0 // Amarelo -> Azul

#define BLACK 0xFFFF // Branco -> Preto

#define MINPRESSURE 10

#define MAXPRESSURE 1000

/*_______Atribuídos______*/



/*____Calibrar TFT LCD_____*/

#define TS_MINX 118

#define TS_MINY 78

#define TS_MAXX 894

#define TS_MAXY 891

/*______Fim da Calibração______*/



TouchScreen ts = TouchScreen(XP, YP, XM, YM, 300); // 300 é a sensibilidade

MCUFRIEND_kbv tft; // Inicia o objeto da MCUFRIEND_kbv



String symbol[4][4] = {

{ "7", "8", "9", "D" },

{ "4", "5", "6", "C" },

{ "1", "2", "3", "E" },

{ "-", "0", "M", "" }

};



int X, Y;

String entrada = ""; // Armazena os caracteres digitados na maquininha



void setup() {

Serial.begin(9600); // Usa o monitor serial para depuração (debug)

tft.reset(); // Sempre reseta ao iniciar



uint16_t ID = tft.readID(); // Detecta automaticamente o ID do controlador LCD

Serial.print("LCD ID: 0x");

Serial.println(ID, HEX);



// Se o readID retornar 0 ou 0xFFFF (comum em alguns clones), força o 0x9341

if (ID == 0x0000 || ID == 0xFFFF) {

ID = 0x9341;

}



tft.begin(ID); // Inicia o display com o ID detectado

tft.setRotation(0); // Mantém a mesma orientação do seu código

tft.fillScreen(WHITE);



IntroScreen();


draw_BoxNButtons();

DisplayInput();

}



void loop() {

TSPoint p = waitTouch();

X = p.x;

Y = p.y;

Serial.print(X);

Serial.print(',');

Serial.println(Y);



DetectButtons();

DisplayInput();



delay(250);

}



//Irá mudar após calibração do touchscreen

TSPoint waitTouch() {

TSPoint p;

do {

p = ts.getPoint();

pinMode(XM, OUTPUT);

pinMode(YP, OUTPUT);

} while ((p.z < MINPRESSURE) || (p.z > MAXPRESSURE));

p.x = map(p.x, TS_MINX, TS_MAXX, 0, 240);

p.y = map(p.y, TS_MINY, TS_MAXY, 0, 320);

return p;

}



void appendChar(char c) {

if (entrada.length() < 10) { // Limite de caracteres no visor

entrada += c;

}

}



void deleteOneChar() {

if (entrada.length() > 0) {

entrada.remove(entrada.length() - 1);

}

}



void clearAllChars() {

entrada = "";

}



void DetectButtons()

{

// Coluna 1 (X: 0..60) -> linhas visuais na grade:

// Y 80..140 -> "7" | Y 140..200 -> "4" | Y 200..260 -> "1" | Y 260..320 -> "-"

if (X > 0 && X < 60)

{

if (Y > 80 && Y < 140)

{ Serial.println("Botao 7"); appendChar('7'); }

else if (Y > 140 && Y < 200)

{ Serial.println("Botao 4"); appendChar('4'); }

else if (Y > 200 && Y < 260)

{ Serial.println("Botao 1"); appendChar('1'); }

else if (Y > 260 && Y < 320)

{ Serial.println("Botao -"); appendChar('-'); }

}



// Coluna 2 (X: 60..120) -> "8", "5", "2", "0"

if (X >= 60 && X < 120)

{

if (Y > 80 && Y < 140)

{ Serial.println("Botao 8"); appendChar('8'); }

else if (Y > 140 && Y < 200)

{ Serial.println("Botao 5"); appendChar('5'); }

else if (Y > 200 && Y < 260)

{ Serial.println("Botao 2"); appendChar('2'); }

else if (Y > 260 && Y < 320)

{ Serial.println("Botao 0"); appendChar('0'); }

}



// Coluna 3 (X: 120..180) -> "9", "6", "3", "M"

if (X >= 120 && X < 180)

{

if (Y > 80 && Y < 140)

{ Serial.println("Botao 9"); appendChar('9'); }

else if (Y > 140 && Y < 200)

{ Serial.println("Botao 6"); appendChar('6'); }

else if (Y > 200 && Y < 260)

{ Serial.println("Botao 3"); appendChar('3'); }

else if (Y > 260 && Y < 320)

{ Serial.println("Botao M"); appendChar('M'); }

}



// Coluna 4 (X: 180..240) -> "D" (apaga tudo), "C" (apaga 1 caractere), "E" unificado (Y: 200..320)

if (X >= 180 && X < 240)

{

if (Y > 80 && Y < 140)

{

Serial.println("Botao D (Apagar tudo)");

clearAllChars();

}

else if (Y > 140 && Y < 200)

{

Serial.println("Botao C (Corrige 1 caractere)");

deleteOneChar();

}

else if (Y > 200 && Y < 320)

{

Serial.print("Botao E (Confirmar): ");

Serial.println(entrada);

}

}

}



void DisplayInput()

{

tft.fillRect(0, 0, 240, 80, WHITE); // Limpa área do visor

tft.setCursor(10, 24);

tft.setTextSize(3);

tft.setTextColor(BLACK);

tft.println(entrada);

}



void printCenteredX(const char* texto, int y, uint8_t size, uint16_t color)

{

// Cada caractere na fonte padrão ocupa 6 pixels de largura * textSize

int larguraTexto = strlen(texto) * 6 * size;

int x = (tft.width() - larguraTexto) / 2;

if (x < 0) x = 0;



tft.setTextSize(size);

tft.setTextColor(color);

tft.setCursor(x, y);

tft.print(texto);

}



void IntroScreen()

{

printCenteredX("Maquina", 120, 3, RED);

printCenteredX("Anti-Spy", 160, 3, RED);

printCenteredX("PUC-Rio", 220, 2, BLUE);

delay(1800);

}



void draw_BoxNButtons()

{

// Desenha a caixa de resultado/entrada

tft.fillRect(0, 0, 240, 80, WHITE);



// Desenha a primeira coluna

tft.fillRect(0, 260, 60, 60, BLACK);

tft.fillRect(0, 200, 60, 60, BLACK);

tft.fillRect(0, 140, 60, 60, BLACK);

tft.fillRect(0, 80, 60, 60, BLACK);



//
