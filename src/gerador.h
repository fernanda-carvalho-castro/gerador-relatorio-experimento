// Gerador de relatório de experimento.
//
// Lê os dados de um experimento de um arquivo de configuração
// (chave = valor) e monta um relatório de texto estruturado em seções,
// com data e hora registradas automaticamente.
//
// Projeto pessoal de portfólio: todos os campos são genéricos e os dados
// de exemplo são fictícios.

#pragma once

#include <fstream>
#include <sstream>
#include <string>

struct ParametrosExperimento
{
    std::string caminhoSaida = "relatorio_experimento.txt";

    std::string equipamento;
    std::string operador;
    std::string problemaNaPartida;
    std::string temperaturaInicial;
    std::string temperaturaFinal;
    std::string versaoSoftware;
    std::string versaoFirmware;

    std::string experimento;
    std::string proposito;
    std::string calibracaoHora;
    std::string calibracaoTemperatura;
    std::string configuracao;

    std::string iluminacao;
    std::string porta;
    std::string wifi;
    std::string arCondicionado;
    std::string observacoes;
};

inline std::string aparar(const std::string& texto)
{
    const auto inicio = texto.find_first_not_of(" \t\r\n");
    if (inicio == std::string::npos) return "";
    const auto fim = texto.find_last_not_of(" \t\r\n");
    return texto.substr(inicio, fim - inicio + 1);
}

// Lê o arquivo de configuração no formato "chave = valor".
// Linhas vazias e comentários (#) são ignorados. Chaves desconhecidas
// são relatadas em `erro` para evitar erros de digitação silenciosos.
inline bool lerConfiguracao(const std::string& caminho,
                            ParametrosExperimento& dados,
                            std::string& erro)
{
    std::ifstream arquivo(caminho);
    if (!arquivo)
    {
        erro = "Nao foi possivel abrir o arquivo de configuracao: " + caminho;
        return false;
    }

    std::string linha;
    int numeroLinha = 0;
    while (std::getline(arquivo, linha))
    {
        numeroLinha++;
        const std::string limpa = aparar(linha);
        if (limpa.empty() || limpa[0] == '#') continue;

        const auto posIgual = limpa.find('=');
        if (posIgual == std::string::npos)
        {
            erro = "Linha " + std::to_string(numeroLinha) + " sem '=': " + limpa;
            return false;
        }

        const std::string chave = aparar(limpa.substr(0, posIgual));
        const std::string valor = aparar(limpa.substr(posIgual + 1));

        if (chave == "caminho_saida") dados.caminhoSaida = valor;
        else if (chave == "equipamento") dados.equipamento = valor;
        else if (chave == "operador") dados.operador = valor;
        else if (chave == "problema_na_partida") dados.problemaNaPartida = valor;
        else if (chave == "temperatura_inicial") dados.temperaturaInicial = valor;
        else if (chave == "temperatura_final") dados.temperaturaFinal = valor;
        else if (chave == "versao_software") dados.versaoSoftware = valor;
        else if (chave == "versao_firmware") dados.versaoFirmware = valor;
        else if (chave == "experimento") dados.experimento = valor;
        else if (chave == "proposito") dados.proposito = valor;
        else if (chave == "calibracao_hora") dados.calibracaoHora = valor;
        else if (chave == "calibracao_temperatura") dados.calibracaoTemperatura = valor;
        else if (chave == "configuracao") dados.configuracao = valor;
        else if (chave == "iluminacao") dados.iluminacao = valor;
        else if (chave == "porta") dados.porta = valor;
        else if (chave == "wifi") dados.wifi = valor;
        else if (chave == "ar_condicionado") dados.arCondicionado = valor;
        else if (chave == "observacoes") dados.observacoes = valor;
        else
        {
            erro = "Chave desconhecida na linha " + std::to_string(numeroLinha) + ": " + chave;
            return false;
        }
    }
    return true;
}

// Monta o texto do relatório. `data` e `hora` vêm de fora para a função
// ser testável sem depender do relógio do sistema.
inline std::string montarRelatorio(const ParametrosExperimento& dados,
                                   const std::string& data,
                                   const std::string& hora)
{
    std::ostringstream relatorio;

    relatorio << "A - \tData: " << data << "\n";
    relatorio << "\tHora: " << hora << "\n\n";

    relatorio << "B - Equipamento: " << dados.equipamento << "\n";
    relatorio << "B1 - Hora em que ligou: " << hora << "\n";
    relatorio << "B2 - Quem ligou? " << dados.operador << "\n";
    relatorio << "B3 - Algum problema durante a partida? " << dados.problemaNaPartida << "\n";
    relatorio << "B4 - Temperatura do Equipamento:\n";
    relatorio << "\tInicio: " << dados.temperaturaInicial << " °C\n";
    relatorio << "\tTermino: " << dados.temperaturaFinal << " °C\n\n";
    relatorio << "B5 - Versao do software: " << dados.versaoSoftware << "\n";
    relatorio << "B6 - Versao do firmware: " << dados.versaoFirmware << "\n\n";

    relatorio << "C - Experimento em Curso: " << dados.experimento << "\n\n";
    relatorio << "C1 - Proposito: " << dados.proposito << "\n";
    relatorio << "C2 - Calibracao:\n";
    relatorio << "\tRealizada as: " << dados.calibracaoHora << "\n";
    relatorio << "\tTemperatura do sistema: " << dados.calibracaoTemperatura << " °C\n";
    relatorio << "C3 - Configuracao: " << dados.configuracao << "\n\n";

    relatorio << "C4 - Condicoes do ambiente\n";
    relatorio << "\tIluminacao: " << dados.iluminacao << "\n";
    relatorio << "\tPorta: " << dados.porta << "\n";
    relatorio << "\tWifi: " << dados.wifi << "\n";
    relatorio << "\tAr condicionado: " << dados.arCondicionado << "\n";
    relatorio << "\tObservacoes: " << dados.observacoes << "\n";

    return relatorio.str();
}

inline bool salvarRelatorio(const std::string& caminho,
                            const std::string& conteudo,
                            std::string& erro)
{
    std::ofstream arquivo(caminho);
    if (!arquivo)
    {
        erro = "Nao foi possivel criar o arquivo de saida: " + caminho;
        return false;
    }
    arquivo << conteudo;
    return true;
}
