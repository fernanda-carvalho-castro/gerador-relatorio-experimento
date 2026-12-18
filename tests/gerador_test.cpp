#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>

#include "gerador.h"

namespace fs = std::filesystem;

namespace
{

std::string escreverArquivoTemporario(const std::string& nome,
                                      const std::string& conteudo)
{
    const auto caminho = fs::temp_directory_path() / nome;
    std::ofstream arquivo(caminho);
    arquivo << conteudo;
    return caminho.string();
}

} // namespace

TEST(GeradorTest, LeConfiguracaoValida)
{
    const std::string caminho = escreverArquivoTemporario(
        "gerador_test_config.cfg",
        "# comentario ignorado\n"
        "equipamento = Bancada de testes 01\n"
        "operador = Fernanda\n"
        "temperatura_inicial = 22.5\n");

    ParametrosExperimento dados;
    std::string erro;
    ASSERT_TRUE(lerConfiguracao(caminho, dados, erro)) << erro;
    EXPECT_EQ(dados.equipamento, "Bancada de testes 01");
    EXPECT_EQ(dados.operador, "Fernanda");
    EXPECT_EQ(dados.temperaturaInicial, "22.5");
}

TEST(GeradorTest, RejeitaChaveDesconhecida)
{
    const std::string caminho = escreverArquivoTemporario(
        "gerador_test_invalido.cfg", "chave_que_nao_existe = 123\n");

    ParametrosExperimento dados;
    std::string erro;
    EXPECT_FALSE(lerConfiguracao(caminho, dados, erro));
    EXPECT_NE(erro.find("chave_que_nao_existe"), std::string::npos);
}

TEST(GeradorTest, RejeitaArquivoInexistente)
{
    ParametrosExperimento dados;
    std::string erro;
    EXPECT_FALSE(lerConfiguracao("/caminho/que/nao/existe.cfg", dados, erro));
}

TEST(GeradorTest, MontaRelatorioComSecoesEDataHora)
{
    ParametrosExperimento dados;
    dados.equipamento = "Bancada de testes 01";
    dados.operador = "Fernanda";
    dados.temperaturaInicial = "22.5";
    dados.temperaturaFinal = "24.1";
    dados.experimento = "Caracterizacao termica";

    const std::string relatorio = montarRelatorio(dados, "18/12/2026", "16:53:09");

    EXPECT_NE(relatorio.find("Data: 18/12/2026"), std::string::npos);
    EXPECT_NE(relatorio.find("Hora: 16:53:09"), std::string::npos);
    EXPECT_NE(relatorio.find("B - Equipamento: Bancada de testes 01"), std::string::npos);
    EXPECT_NE(relatorio.find("Inicio: 22.5"), std::string::npos);
    EXPECT_NE(relatorio.find("Termino: 24.1"), std::string::npos);
    EXPECT_NE(relatorio.find("C - Experimento em Curso: Caracterizacao termica"),
              std::string::npos);
}

TEST(GeradorTest, SalvaRelatorioEmArquivo)
{
    const auto caminho = (fs::temp_directory_path() / "gerador_test_saida.txt").string();

    std::string erro;
    ASSERT_TRUE(salvarRelatorio(caminho, "conteudo de teste\n", erro)) << erro;

    std::ifstream arquivo(caminho);
    std::string conteudo((std::istreambuf_iterator<char>(arquivo)),
                         std::istreambuf_iterator<char>());
    EXPECT_EQ(conteudo, "conteudo de teste\n");
}

TEST(GeradorTest, FalhaAoSalvarEmCaminhoInvalido)
{
    std::string erro;
    EXPECT_FALSE(salvarRelatorio("/pasta/inexistente/relatorio.txt", "x", erro));
}
