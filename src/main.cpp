// Gerador de relatório de experimento (interface de linha de comando).
//
// Uso:
//   gerador <arquivo_de_configuracao> [arquivo_de_saida]
//
// Códigos de saída:
//   0 = relatório gerado com sucesso
//   1 = erro de uso ou de configuração
//   2 = erro ao salvar o relatório
//
// Os códigos de saída permitem que outros programas (como um crivo de
// testes) percebam falhas sem precisar ler o texto da tela.

#include <ctime>
#include <iostream>
#include <string>

#include "gerador.h"

namespace
{

std::string formatarAgora(const char* formato)
{
    const std::time_t agora = std::time(nullptr);
    std::tm tempoLocal{};
    localtime_r(&agora, &tempoLocal);
    char buffer[32];
    std::strftime(buffer, sizeof(buffer), formato, &tempoLocal);
    return buffer;
}

void mostrarUso()
{
    std::cout << "Uso: gerador <arquivo_de_configuracao> [arquivo_de_saida]\n"
              << "O arquivo de configuracao usa o formato 'chave = valor'.\n"
              << "Veja exemplos/experimento_exemplo.cfg para um modelo.\n";
}

} // namespace

int main(int argc, char* argv[])
{
    if (argc < 2 || argc > 3)
    {
        mostrarUso();
        return 1;
    }

    ParametrosExperimento dados;
    std::string erro;
    if (!lerConfiguracao(argv[1], dados, erro))
    {
        std::cerr << "Erro: " << erro << "\n";
        return 1;
    }

    if (argc == 3)
    {
        dados.caminhoSaida = argv[2];
    }

    const std::string relatorio = montarRelatorio(
        dados, formatarAgora("%d/%m/%Y"), formatarAgora("%H:%M:%S"));

    if (!salvarRelatorio(dados.caminhoSaida, relatorio, erro))
    {
        std::cerr << "Erro: " << erro << "\n";
        return 2;
    }

    std::cout << "Arquivo salvo: " << dados.caminhoSaida << "\n";
    return 0;
}
