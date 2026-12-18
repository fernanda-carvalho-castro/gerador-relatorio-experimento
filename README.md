# 📋 Gerador de Relatório de Experimento em C++

Programa em C++ que automatiza a documentação de experimentos de laboratório: ele lê os dados do ensaio de um arquivo de configuração, registra data e hora automaticamente e gera um relatório de texto estruturado em seções — equipamento e partida, temperaturas, versões, calibração e condições do ambiente.

![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![GoogleTest](https://img.shields.io/badge/GoogleTest-4285F4?style=for-the-badge&logo=google&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-064F8C?style=for-the-badge&logo=cmake&logoColor=white)
![Linux](https://img.shields.io/badge/Linux-FCC624?style=for-the-badge&logo=linux&logoColor=black)

## Como funciona

1. Os dados do experimento ficam em um arquivo de configuração no formato `chave = valor` (veja `exemplos/experimento_exemplo.cfg`).
2. O programa valida a configuração — chaves desconhecidas ou linhas malformadas geram erro claro, com o número da linha.
3. O relatório é montado em seções (A: data e hora · B: equipamento · C: experimento e ambiente) e salvo no caminho configurado.
4. Os códigos de saída permitem automação: **0** = sucesso, **1** = erro de uso/configuração, **2** = erro ao salvar — outros programas detectam a falha sem ler o texto da tela.

## Como compilar e rodar

Requisitos: compilador C++17 e CMake 3.14+ (o GoogleTest é baixado automaticamente).

```bash
cmake -S . -B build
cmake --build build
./build/gerador exemplos/experimento_exemplo.cfg
```

Rodar os testes:

```bash
cd build && ctest --output-on-failure
```

## Saída de exemplo

```
A - 	Data: 18/12/2026
	Hora: 16:54:46

B - Equipamento: Bancada de testes 01
B1 - Hora em que ligou: 16:54:46
B2 - Quem ligou? Fernanda
B3 - Algum problema durante a partida? Nenhum
B4 - Temperatura do Equipamento:
	Inicio: 22.5 °C
	Termino: 24.1 °C

B5 - Versao do software: 1.4.2
B6 - Versao do firmware: 2.0.1

C - Experimento em Curso: Caracterizacao termica da bancada

C1 - Proposito: Verificar a estabilidade de temperatura durante o ensaio
C2 - Calibracao:
	Realizada as: 10:30
	Temperatura do sistema: 23.0 °C
C3 - Configuracao: Sensor na posicao central, amostragem a cada 10 s

C4 - Condicoes do ambiente
	Iluminacao: Acesa
	Porta: Fechada
	Wifi: Desligado
	Ar condicionado: Ligado em 22 °C
	Observacoes: Ensaio concluido sem intercorrencias
```

## Estrutura

```
gerador-relatorio-experimento/
├── src/
│   ├── gerador.h    # leitura da configuração, montagem e salvamento do relatório
│   └── main.cpp     # interface de linha de comando e códigos de saída
├── tests/
│   └── gerador_test.cpp  # testes com GoogleTest
├── exemplos/
│   └── experimento_exemplo.cfg
└── CMakeLists.txt
```

## O que este projeto demonstra

- Automação de documentação técnica em C++
- Leitura e validação de arquivos de configuração com mensagens de erro claras
- Códigos de saída bem definidos para integração com outros programas e testes automatizados
- Separação entre lógica testável (`gerador.h`) e interface de linha de comando (`main.cpp`)
- Testes unitários com GoogleTest cobrindo leitura, montagem e salvamento do relatório

---

*Projeto pessoal de portfólio. Todos os campos são genéricos e os dados de exemplo são fictícios.*
