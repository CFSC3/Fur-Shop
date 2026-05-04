# 🛒 Fur Shop - Sistema de Mercado em C

Um sistema de gerenciamento de vendas e inventário para terminal, desenvolvido em C, focado na experiência do usuário e organização de dados.

## 📝 Sobre o Projeto
O **Fur Shop** é uma aplicação de linha de comando que simula o fluxo completo de um mercado. O sistema permite desde o cadastro administrativo de produtos até a jornada de compra do cliente, incluindo a gestão de um carrinho de compras dinâmico.

O projeto destaca o uso de **structs aninhadas** (Carrinho dentro de Produto) e o controle de fluxo através de menus interativos, utilizando funções específicas do Windows para garantir a codificação de caracteres correta (UTF-8) no terminal.

## ✨ Funcionalidades
- ✅ **Cadastro de Produtos:** Registro de nome e preço, com geração automática de códigos identificadores.
- ✅ **Listagem Dinâmica:** Visualização de todos os itens disponíveis no inventário.
- ✅ **Sistema de Carrinho:** - Adição de produtos por código.
  - Incremento inteligente de quantidade caso o item já esteja no carrinho.
  - Visualização detalhada de itens e quantidades.
- ✅ **Fechamento de Pedido:** Cálculo automatizado do valor total da compra e limpeza do carrinho após a finalização.
- ✅ **Interface Amigável:** Uso de cores ANSI para facilitar a navegação e funções de `Sleep` para um feedback mais natural ao usuário.

## 🛠️ Tecnologias Utilizadas
- **Linguagem:** C
- **Bibliotecas Padrão:** `stdio.h`, `stdlib.h`, `string.h`.
- **Dependências de Sistema:** `windows.h` (para suporte a UTF-8 e pausas no sistema).

## 📸 Demonstração
<div align="center">
  <img src="FurShop/img/img1.png" width="500px">
  <img src="FurShop/img/img2.png" width="500px">
  <img src="FurShop/img/img3.png" width="500px">
  <img src="FurShop/img/img4.png" width="500px">
  <img src="FurShop/img/img5.png" width="500px">
  <img src="FurShop/img/img6.png" width="500px">
</div>

## 🚀 Como Executar

### Pré-requisitos
* Ter um compilador de C instalado (como o **gcc**).
* Ambiente **Windows** (devido à biblioteca `windows.h`).

### Passo a passo
1. **Clone o repositório:**
   ```bash
   git clone [https://github.com/CFSC3/Fur-Shop.git](https://github.com/CFSC3/Fur-Shop.git)

2. **Compile o código:**
   ```bash
   gcc mercado.c -o furshop
   
3. **Execute o programa:**
   ```bash
   ./furshop
