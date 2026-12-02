int main() {
  int a = 2;
  int b = 0;
  
  switch(a) {
    case 1:
      b = 10;
      break;
    case 2:
      b = 20;
      break;
    default:
      b = 30;
      break;
  }
  
  return b;
}
