#include <stdio.h>

typedef struct {
  int quociente;
  int resto;
} DivMod;

DivMod divmod_fn(int dividendo, int divisor) {
  DivMod res;
  res.quociente = dividendo / divisor;
  res.resto = dividendo % divisor;
  return res;
}

int main() {
  int a = 0, b = 0;
  int x = 0, y = 0, z = 0;
  int q = 0, r = 0;

  // 1. Atribuição múltipla: a, b := 10, 20
  {
    int tmp0 = 10;
    int tmp1 = 20;
    a = tmp0;
    b = tmp1;
  }
  printf("Atribuicao multipla: a=%d, b=%d\n", a, b);

  // 2. Troca simultânea: a, b := b, a
  // Avalia todo o lado direito antes de armazenar nos alvos
  {
    int tmp0 = b;
    int tmp1 = a;
    a = tmp0;
    b = tmp1;
  }
  printf("Troca (a, b := b, a): a=%d, b=%d\n", a, b);

  // 3. Tupla com dependência cruzada: (a, b) := (b, a + b)
  {
    int tmp0 = b;
    int tmp1 = a + b;
    a = tmp0;
    b = tmp1;
  }
  printf("Tupla ((a, b) := (b, a + b)): a=%d, b=%d\n", a, b);

  // 4. Encadeamento: x := y := z := 42
  x = y = z = 42;
  printf("Encadeamento (x := y := z := 42): x=%d, y=%d, z=%d\n", x, y, z);

  // 5. Desempacotamento de retorno múltiplo: q, r := divmod(17, 5)
  DivMod dm = divmod_fn(17, 5);
  q = dm.quociente;
  r = dm.resto;
  printf("Desempacotamento (q, r := divmod(17, 5)): q=%d, r=%d\n", q, r);

  return 0;
}
