#ifndef IMAGEM_HPP
#define IMAGEM_HPP

#include<string>
#include<vector>

class imagem {
    private:
    int larguraOriginal;
    int alturaOriginal;
    int larguraUtil;
    int larguraPeca;
    int alturaPeca;
    int tamanhoTab;
    std::vector<unsigned char> pixelsOriginais;

    public:
    imagem(const std::string& caminho, int N);

    int getLarguraUtil() const;
    int getAlturaUtil() const;
    int getlarguraPeca() const;
    int getalturaPeca() const;

    bool SalvarEstadoTabuleiro(const std::vector<std::vector<int>>& grade, const std::string& caminhoSaida) const;
};

#endif
