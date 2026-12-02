# Exemplos de Geração de Código LLVM [[llvm-codegen-samples](https://github.com/rogerioag/llvm-codegen-samples)]

Repositório de exemplos de geração de código intermediário do [`LLVM`](https://llvm.org/), o [`LLVM-IR`](https://llvm.org/docs/LangRef.html) utilizando as `LLVM C API` e [`llvmlite`](https://github.com/numba/llvmlite) (Python).

São apresentadas implementações seguindo a nomenclatura:

+ **Ref**: De referência exemplo escrito em `C` compilado com o `clang`.
+ **C**: Implementação utilizando `LLVM C API`.
+ **Python**: Implementação utilizando `llvmlite`.

Os exemplos estão organizados em ordem crescente de dificuldade:

## Exemplos:

+ [Criação de Módulo](src/modulo)
    - [Ref](src/modulo/ref)
    - [C](src/modulo/C)
    - [Python](src/modulo/python)

+ [Declaração de Variáveis](src/vars)
    - [Ref](src/vars/ref)
    - [C](src/vars/C)
    - [Python](src/vars/python)

+ [Atribuição e Expressões](src/atribuicao)
    - [Ref](src/atribuicao/ref)
    - [C](src/atribuicao/C)
    - [Python](src/atribuicao/python)

+ [Atribuição com Múltiplos Alvos](src/atribuicao-multiplos-alvos)
    - [Ref](src/atribuicao-multiplos-alvos/ref)
    - [C](src/atribuicao-multiplos-alvos/C)
    - [Python](src/atribuicao-multiplos-alvos/python)

+ [Instruções Lógicas e Aritméticas](src/instrucoes-logicas-aritmeticas)
    - [Ref](src/instrucoes-logicas-aritmeticas/ref)
    - [C](src/instrucoes-logicas-aritmeticas/C)
    - [Python](src/instrucoes-logicas-aritmeticas/python)

+ [Coerção](src/coercao)
    - [Ref](src/coercao/ref)
    - [Python](src/coercao/python)

+ [Declaração de Array 1d](src/array-1d)
    - [Ref](src/array-1d/ref)
    - [C](src/array-1d/C)
    - [Python](src/array-1d/python)

+ [Declaração de Array 2d](src/array-2d)
    - [Ref](src/array-2d/ref)
    - [C](src/array-2d/C)
    - [Python](src/array-2d/python)

+ [Ponteiros](src/ponteiros)
    - [Ref](src/ponteiros/ref)
    - [C](src/ponteiros/C)
    - [Python](src/ponteiros/python)

+ [Estruturas (`struct`)](src/struct)
    - [Ref](src/struct/ref)
    - [C](src/struct/C)
    - [Python](src/struct/python)

+ [Strings](src/strings)
    - [Ref](src/strings/ref)
    - [C](src/strings/C)
    - [Python](src/strings/python)

+ [Declaração da Função `main`](src/funcao-main)
    - [Ref](src/funcao-main/ref)
    - [C](src/funcao-main/C)
    - [Python](src/funcao-main/python)

+ [Comando de Seleção: If Simples](src/if-simples)
    - [Ref](src/if-simples/ref)
    - [C](src/if-simples/C)
    - [Python](src/if-simples/python)

+ [Comando de Seleção: If Composto](src/if-composto)
    - [Ref](src/if-composto/ref)
    - [C](src/if-composto/C)
    - [Python](src/if-composto/python)

+ [Comando de Seleção: If Composto 2](src/if-composto2)
    - [Ref](src/if-composto2/ref)
    - [C](src/if-composto2/C)
    - [Python](src/if-composto2/python)

+ [Comando de Seleção: If Aninhado](src/if-aninhado)
    - [Ref](src/if-aninhado/ref)
    - [C](src/if-aninhado/C)
    - [Python](src/if-aninhado/python)

+ [Comando de Seleção: If 1](src/if-1)
    - [Ref](src/if-1/ref)
    - [C](src/if-1/C)
    - [Python](src/if-1/python)

+ [Comando de Seleção: If 2](src/if-2)
    - [Ref](src/if-2/ref)
    - [C](src/if-2/C)
    - [Python](src/if-2/python)

+ [Comando de Seleção: If 3](src/if-3)
    - [Ref](src/if-3/ref)
    - [Python](src/if-3/python)

+ [Comando de Seleção: Switch](src/switch)
    - [Ref](src/switch/ref)
    - [C](src/switch/C)
    - [Python](src/switch/python)

+ [Comando de Seleção: Phi](src/phi)
    - [Ref](src/phi/ref)
    - [C](src/phi/C)
    - [Python](src/phi/python)

+ [Repetição: Repeat..until](src/repeat-until)
    - [Ref](src/repeat-until/ref)
    - [C](src/repeat-until/C)
    - [Python](src/repeat-until/python)

+ [Repetição: Do...while](src/do-while)
    - [Ref](src/do-while/ref)
    - [C](src/do-while/C)
    - [Python](src/do-while/python)

+ [Repetição: While](src/while)
    - [Ref](src/while/ref)
    - [C](src/while/C)
    - [Python](src/while/python)

+ [Repetição: For loop](src/for)
    - [Ref](src/for/ref)
    - [C](src/for/C)
    - [Python](src/for/python)

+ [Function Parameters](src/params)
    - [Ref](src/params/ref)
    - [C](src/params/C)
    - [Python](src/params/python)

+ [Chamada de Função: Call Function](src/call-function)
    - [Ref](src/call-function/ref)
    - [C](src/call-function/C)
    - [Python](src/call-function/python)

+ [Função com Múltiplos Valores de Retorno](src/function-with-multiple-return-values)
    - [Ref](src/function-with-multiple-return-values/ref)
    - [C](src/function-with-multiple-return-values/C)
    - [Python](src/function-with-multiple-return-values/python)

+ [Chamada de Funções Aninhadas: Nested Call Functions](src/nested-call-function)
    - [Ref](src/nested-call-function/ref)
    - [C](src/nested-call-function/C)
    - [Python](src/nested-call-function/python)

+ [Chamada de Função Externa: Call External Function](src/call-external-function)
    - [Ref](src/call-external-function/ref)
    - [C](src/call-external-function/C)
    - [Python](src/call-external-function/python)

+ [Chamada a `printf`](src/call-printf)
    - [Ref](src/call-printf/ref)
    - [C](src/call-printf/C)
    - [Python](src/call-printf/python)

+ [Chamada a `scanf`](src/call-scanf)
    - [Ref](src/call-scanf/ref)
    - [C](src/call-scanf/C)
    - [Python](src/call-scanf/python)

+ [Funções Leia e escreva](src/leia-escreva)
    - [Ref](src/leia-escreva/ref)
    - [C](src/leia-escreva/C)
    - [Python](src/leia-escreva/python)

+ [Scanf](src/scanf)
    - [C](src/scanf/C)
    - [Python](src/scanf/python)

+ [Exemplo: Hello World](src/hello)
    - [Ref](src/hello/ref)
    - [Python](src/hello/python)

+ [Exemplo: Sum](src/sum)
    - [C](src/sum/C)
    - [Python](src/sum/python)
