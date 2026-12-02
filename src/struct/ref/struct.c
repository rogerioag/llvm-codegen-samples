struct Ponto {
  int x;
  int y;
};

int main() {
  struct Ponto p;
  p.x = 10;
  p.y = 20;
  
  return p.x + p.y;
}
