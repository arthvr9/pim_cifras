#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#ifdef _WIN32
  #include <windows.h>
#endif

// macros de cor ANSI
#define RESET    "\x1b[0m"
#define VERDE    "\x1b[32m"
#define CIANO    "\x1b[36m"
#define AMARELO  "\x1b[33m"
#define VERMELHO "\x1b[31m"
#define NEGRITO  "\x1b[1m"

// limpa o terminal
void limpar_tela() {
  #ifdef _WIN32
    system("cls"); // comando windows
  #else
    system("clear"); // comando linux
  #endif
}

void pausar() {
  printf("\n" AMARELO "Pressione ENTER para continuar..." RESET);
  getchar();
}

// liga o modo VT no Windows pra ANSI funcionar no cmd moderno
void habilitar_cores() {
  #ifdef _WIN32
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD modo = 0;
    if (GetConsoleMode(h, &modo)) {
      SetConsoleMode(h, modo | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
  #endif
}

// lê um inteiro do stdin com validação - retorna 1 se ok, 0 se falhou
int ler_inteiro(int *destino) {
  if (scanf("%d", destino) != 1) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF); // limpa o buffer
    printf(VERMELHO "Entrada inválida." RESET "\n");
    return 0;
  }
  // descarta o \n que ficou pendurado
  int c;
  while ((c = getchar()) != '\n' && c != EOF);
  return 1;
}

// lê uma linha e tira o \n; retorna 1 se a mensagem não é vazia
int ler_mensagem(char *buf, size_t tam) {
  if (!fgets(buf, tam, stdin)) return 0;
  buf[strcspn(buf, "\n")] = '\0';
  if (buf[0] == '\0') {
    printf(VERMELHO "Mensagem vazia, operação cancelada." RESET "\n");
    return 0;
  }
  return 1;
}

// desloca as letras do texto com base em um valor chave
void cifra_cesar_encriptar(char *texto, int chave) {
  // normaliza pra evitar módulo negativo: ((k % 26) + 26) % 26
  int k = ((chave % 26) + 26) % 26;
  for (int i = 0; texto[i] != '\0'; i++) {
    char c = texto[i];
    if (isalpha((unsigned char)c)) {
      char base = islower((unsigned char)c) ? 'a' : 'A';
      texto[i] = (c - base + k) % 26 + base;
    }
  }
}

// reverte o deslocamento com base na chave
void cifra_cesar_decriptar(char *texto, int chave) {
  int k = ((chave % 26) + 26) % 26;
  cifra_cesar_encriptar(texto, 26 - k);
}

// substitui cada letra por outra definida pela chave
void cifra_substituicao_encriptar(char *texto, const char *chave) {
  for (int i = 0; texto[i] != '\0'; i++) {
    char c = texto[i];
    if (isalpha((unsigned char)c)) {
      if (islower((unsigned char)c))
        texto[i] = tolower((unsigned char)chave[c - 'a']);
      else
        texto[i] = toupper((unsigned char)chave[tolower((unsigned char)c) - 'a']);
    }
  }
}

// reverte a substituição (monta uma table inversa)
void cifra_substituicao_decriptar(char *texto, const char *chave) {
  char inversa[26];
  for (int i = 0; i < 26; i++)
    inversa[tolower((unsigned char)chave[i]) - 'a'] = 'a' + i;

  for (int i = 0; texto[i] != '\0'; i++) {
    char c = texto[i];
    if (isalpha((unsigned char)c)) {
      if (islower((unsigned char)c))
        texto[i] = inversa[c - 'a'];
      else
        texto[i] = toupper((unsigned char)inversa[tolower((unsigned char)c) - 'a']);
    }
  }
}

// embaralha as letras com base em um número de colunas
void cifra_transposicao_encriptar(const char *texto, char *resultado, int chave) {
  int len = strlen(texto);
  int pos = 0;
  for (int i = 0; i < chave; i++) {
    for (int j = i; j < len; j += chave) {
      resultado[pos++] = texto[j];
    }
  }
  resultado[pos] = '\0';
}

// reorganiza as letras para voltar ao texto original
// funciona com qualquer tamanho: as primeiras (len % chave) colunas têm um char a mais
void cifra_transposicao_decriptar(const char *texto, char *resultado, int chave) {
  int len = strlen(texto);
  int linhas = (len + chave - 1) / chave; // altura da coluna "cheia"
  int sobra = len % chave;                 // quantas colunas ganham o char extra
  if (sobra == 0) sobra = chave;           // texto múltiplo: todas têm altura cheia

  // percorre coluna por coluna respeitando o tamanho real de cada uma
  int inicio = 0;
  for (int col = 0; col < chave; col++) {
    int altura = (col < sobra) ? linhas : linhas - 1;
    for (int r = 0; r < altura; r++)
      resultado[r * chave + col] = texto[inicio + r];
    inicio += altura; // próxima coluna começa onde esta acabou
  }
  resultado[len] = '\0';
}

// tela de boas-vindas com apresentação e instruções
void tela_inicial() {
  limpar_tela();
  printf(CIANO NEGRITO);
  printf("=============================================\n");
  printf("       FERRAMENTA DIDÁTICA DE CIFRAS\n");
  printf("           PIM - UNIP / Criptografia\n");
  printf("=============================================\n");
  printf(RESET);
  printf("\nEsta ferramenta demonstra três cifras clássicas:\n");
  printf("  - " AMARELO "César" RESET ": desloca cada letra por uma chave numérica.\n");
  printf("  - " AMARELO "Substituição" RESET ": troca cada letra usando um alfabeto embaralhado.\n");
  printf("  - " AMARELO "Transposição" RESET ": reorganiza letras em colunas (chave = nº de colunas).\n");
  printf("\nComo usar:\n");
  printf("  1. Escolha uma cifra no menu.\n");
  printf("  2. Selecione Criptografar ou Descriptografar.\n");
  printf("  3. Digite a mensagem e a chave quando solicitado.\n");
  printf("\nDica: use a opção " AMARELO "4 - Sobre as cifras" RESET " pra ver explicações detalhadas.\n");
  pausar();
}

void tela_sobre() {
  limpar_tela();
  printf(CIANO NEGRITO "===== SOBRE AS CIFRAS =====\n" RESET);
  printf("\n" AMARELO "Cifra de César" RESET "\n");
  printf("Uma das mais antigas, usada por Júlio César. Cada letra do texto é\n");
  printf("deslocada um número fixo de posições no alfabeto (a chave). Com chave 3,\n");
  printf("'A' vira 'D', 'B' vira 'E', etc. Simples e fácil de quebrar por força bruta.\n");

  printf("\n" AMARELO "Cifra de Substituição" RESET "\n");
  printf("Generaliza César: em vez de deslocar, troca cada letra por outra segundo\n");
  printf("um alfabeto embaralhado fixo. Há 26! combinações possíveis, mas a análise\n");
  printf("de frequência das letras quebra ela com facilidade em textos longos.\n");

  printf("\n" AMARELO "Cifra de Transposição (colunar)" RESET "\n");
  printf("Não troca letras -- só reorganiza. O texto é escrito em linhas numa grade\n");
  printf("de N colunas (a chave) e lido coluna por coluna. As letras continuam as\n");
  printf("mesmas, mas a ordem muda totalmente.\n");
  pausar();
}

// menu interativo
void menu() {
  int opcao = -1;
  do {
    limpar_tela();
    printf(CIANO NEGRITO "\n===== MENU PRINCIPAL =====\n" RESET);
    printf("1 - Cifra de César\n");
    printf("2 - Cifra de Substituição\n");
    printf("3 - Cifra de Transposição\n");
    printf("4 - Sobre as cifras\n");
    printf("0 - Sair\n");
    printf("Escolha uma opção: ");

    if (!ler_inteiro(&opcao)) { pausar(); continue; }

    limpar_tela();

    if (opcao == 1) {
      int escolha, chave;
      char mensagem[256];
      printf(CIANO NEGRITO "--- Cifra de César ---\n" RESET);
      printf("1 - Criptografar\n2 - Descriptografar\n0 - Voltar\nEscolha: ");
      if (!ler_inteiro(&escolha)) { pausar(); continue; }
      if (escolha == 0) continue;
      if (escolha != 1 && escolha != 2) {
        printf(VERMELHO "Opção inválida!" RESET "\n"); pausar(); continue;
      }

      printf("Digite a mensagem: ");
      if (!ler_mensagem(mensagem, sizeof(mensagem))) { pausar(); continue; }

      printf("Digite a chave numérica: ");
      if (!ler_inteiro(&chave)) { pausar(); continue; }

      if (escolha == 1)
        cifra_cesar_encriptar(mensagem, chave);
      else
        cifra_cesar_decriptar(mensagem, chave);

      printf("\nResultado: " VERDE NEGRITO "%s" RESET "\n", mensagem);
      pausar();
    }

    else if (opcao == 2) {
      int escolha;
      char mensagem[256];
      const char chave_sub[] = "qwertyuiopasdfghjklzxcvbnm"; // mapeamento fixo

      printf(CIANO NEGRITO "--- Cifra de Substituição ---\n" RESET);
      printf("1 - Criptografar\n2 - Descriptografar\n0 - Voltar\nEscolha: ");
      if (!ler_inteiro(&escolha)) { pausar(); continue; }
      if (escolha == 0) continue;
      if (escolha != 1 && escolha != 2) {
        printf(VERMELHO "Opção inválida!" RESET "\n"); pausar(); continue;
      }

      printf("Digite a mensagem: ");
      if (!ler_mensagem(mensagem, sizeof(mensagem))) { pausar(); continue; }

      if (escolha == 1)
        cifra_substituicao_encriptar(mensagem, chave_sub);
      else
        cifra_substituicao_decriptar(mensagem, chave_sub);

      printf("\nResultado: " VERDE NEGRITO "%s" RESET "\n", mensagem);
      pausar();
    }

    else if (opcao == 3) {
      int escolha, chave;
      char mensagem[256], resultado[256];

      printf(CIANO NEGRITO "--- Cifra de Transposição ---\n" RESET);
      printf("1 - Criptografar\n2 - Descriptografar\n0 - Voltar\nEscolha: ");
      if (!ler_inteiro(&escolha)) { pausar(); continue; }
      if (escolha == 0) continue;
      if (escolha != 1 && escolha != 2) {
        printf(VERMELHO "Opção inválida!" RESET "\n"); pausar(); continue;
      }

      printf("Digite a mensagem: ");
      if (!ler_mensagem(mensagem, sizeof(mensagem))) { pausar(); continue; }

      printf("Digite a chave (número de colunas): ");
      if (!ler_inteiro(&chave)) { pausar(); continue; }
      if (chave <= 0) {
        printf(VERMELHO "A chave deve ser maior que zero." RESET "\n");
        pausar(); continue;
      }

      if (escolha == 1)
        cifra_transposicao_encriptar(mensagem, resultado, chave);
      else
        cifra_transposicao_decriptar(mensagem, resultado, chave);

      printf("\nResultado: " VERDE NEGRITO "%s" RESET "\n", resultado);
      pausar();
    }

    else if (opcao == 4) {
      tela_sobre();
    }

    else if (opcao == 0) {
      printf(CIANO "\nSaindo... obrigado por usar a ferramenta!\n" RESET);
    }

    else {
      printf(VERMELHO "Opção inválida!" RESET "\n");
      pausar();
    }

  } while (opcao != 0);
}

int main() {
  habilitar_cores();
  tela_inicial();
  menu();
  return 0;
}
