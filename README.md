# 🎒 Loot System Pro

O **Loot System Pro** é um simulador de gerenciamento de inventário inspirado em sistemas de RPG clássicos. Desenvolvido em **linguagem C**, o projeto utiliza **listas encadeadas dinâmicas** para gerenciar itens, respeitando limites de peso e categorizando-os por raridade.

## ✨ Funcionalidades

- **Gerenciamento dinâmico:** adição e remoção de itens em tempo real usando ponteiros.
- **Sistema de peso:** controle de carga máxima (50.0 unidades). Não permite a entrada de itens que excedam a capacidade da mochila.
- **Sistema de raridade:** identificação visual via cores ANSI no terminal:
  🟢 Comum | 🔵 Raro | 🟣 Épico | 🟡 Lendário
- **Persistência de dados:** salva e carrega o progresso em um arquivo `inventario.txt`.

## 🛠️ Tecnologias utilizadas

- Linguagem C
- Estrutura de dados: lista encadeada simples (*singly linked list*)
- Manipulação de arquivos com `stdio.h` para persistência
- Alocação dinâmica com `malloc` e `free`

## 🚀 Como compilar e executar

É necessário um compilador C, como o **GCC** (no Windows, via MinGW).

```bash
gcc -Wall -o loot-system loot-system.c
./loot-system        # Linux / macOS
loot-system.exe      # Windows
```

O arquivo `inventario.txt` é criado automaticamente na primeira vez que o inventário é salvo.

## 📁 Estrutura

| Arquivo | Descrição |
|---|---|
| `loot-system.c` | Código-fonte completo do simulador |
| `.vscode/tasks.json` | Tarefa de compilação para o VS Code (MinGW) |
