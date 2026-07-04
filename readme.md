# 📂 IndexationService: Serviço Concorrente de Indexação e Pesquisa de Ficheiros (C)

Este é um projeto desenvolvido no âmbito da cadeira de Sistemas Operativos do 2º ano da licenciatura em Engenharia Informática. Consiste num serviço de indexação, consulta e pesquisa concorrente de ficheiros em C, estruturado segundo uma arquitetura Cliente-Servidor. O sistema tira partido de mecanismos de Comunicação Inter-Processos (IPC) de baixo nível (Pipes anónimos e Named Pipes/FIFOs), multiprocessamento concorrente (fork) e gestão avançada de cache em memória utilizando a política LRU (Least Recently Used) suportada pela biblioteca Glib.

---

## ✨ Funcionalidades

✅ **Arquitetura Cliente-Servidor Desacoplada:** Separação do sistema em processos binários independentes (`dclient` e `dserver`) com ciclos de vida isolados.

✅ **Comunicação IPC de Baixo Nível:** Utilização de um FIFO central público para receção de pedidos e criação dinâmica de FIFOs privados por cliente (baseados no PID) para garantir respostas seguras e exclusivas.

✅ **Gestão de Cache Indexada (LRU):** Implementação de uma tabela de dispersão (`GHashTable`) e uma fila de prioridade (`GQueue`) da biblioteca Glib para manter em memória os ficheiros mais acedidos, descartando automaticamente os menos utilizados.

✅ **Pesquisa Concorrente Distribuída:** Divisão dinâmica e segmentação de carga de trabalho entre múltiplos processos filhos (`fork`) para paralelizar pesquisas por palavras-chave recorrendo ao utilitário de sistema `grep`.

✅ **Persistência de Dados Binária:** Salvaguarda física e leitura direta de estruturas de dados e metadados estruturados em disco através de chamadas de sistema POSIX (`open`, `read`, `write`).

---

## 🎯 Tarefas Concluídas

### 🔌 Arquitetura do Sistema e Comunicação Inter-Processos (IPC)
* **Desenho de Canais de Comunicação com FIFOs:** Implementação do Named Pipe central do servidor (`tmp/dfifo`) e lógica de criação dinâmica de pipes de retorno baseados no PID do cliente (`tmp/dclient_<PID>`).
* **Ciclo de Escuta do Servidor:** Estruturação de um processo filho dedicado à leitura contínua do FIFO público e reencaminhamento seguro dos dados para o processo pai através de um pipe anónimo (`pipe`).
* **Protocolo de Mensagens:** Definição e estruturação do formato de strings delimitadas por caracteres (`|`) para empacotamento de comandos e metadados.

### 🧠 Processamento e Gestão de Queries (Query Manager)
* **Desenvolvimento do Parser de Comandos:** Codificação de rotinas de manipulação de strings em C (`strsep`, `strdup`) para ler e validar os campos das mensagens IPC recebidas.
* **Abstração e Ciclo de Vida de Queries:** Criação da estrutura de dados `Query` e das funções de inicialização e destruição para gerir os pedidos dentro do servidor.
* **Mapeamento CLI (Interface de Linha de Comandos):** Associação de argumentos de terminal (`-a`, `-c`, `-d`, `-s`, `-l`) a enumerações internas do sistema (`ADD`, `CONSULT`, `REMOVE`, `SEARCH`, `LIST`).

### 💾 Estruturas de Dados e Gestão de Memória (Index Manager)
* **Modelação de Metadados de Ficheiros:** Desenho da estrutura de dados `File` para armazenamento do ID único (`fid`), título, autores, ano e caminho do ficheiro.
* **Integração com GLib e Tabela Hash:** Mapeamento em cache dos ficheiros indexados utilizando `GHashTable` para otimizar as operações de consulta.
* **Algoritmo de Substituição LRU:** Implementação de controlo de capacidade máxima de cache gerido por uma `GQueue`, promovendo elementos acedidos para a cabeça da fila e removendo os mais antigos (Tail) quando o limite é excedido.
* **I/O de Baixo Nível:** Escrita de rotinas para escrita e leitura de blocos de bytes em disco recorrendo a flags do sistema (`O_CREAT`, `O_TRUNC`, `0644`).

### ⚙️ Programação Concorrente e Pesquisa Paralela
* **Paralelização do Motor de Busca:** Desenvolvimento da lógica concorrente do comando `SEARCH` recorrendo à criação de múltiplos subprocessos via `fork()`.
* **Segmentação Equitativa de Carga:** Criação de algoritmos para calcular e dividir a gama de IDs de ficheiros existentes equitativamente pelo número de processos filhos especificado.
* **Agregação Concorrente de Resultados:** Uso de um pipe partilhado para os processos filhos escreverem de forma concorrente os IDs encontrados via `execl` (chamando o utilitário `grep`), com sincronização controlada no processo pai via `waitpid`.

### 📊 Testes, Qualidade de Código e Otimização
* **Módulo de Testes de Integração:** Desenvolvimento de utilitários (`testsfile.c`, `filecontenttest.c`) para validar de forma automatizada a integridade das propriedades dos ficheiros gravados.
* **Análise de Performance:** Programação de uma rotina de conversão de strings de tempo de execução em milissegundos com renderização gráfica em formato de barras ASCII no terminal.
* **Gestão de Memory Leaks:** Depuração e garantia de desalocação manual de memória dinâmica (`free`) em estruturas complexas e ponteiros de strings para evitar fugas de memória.

---

## 🛠️ Instalação e Dependências

Este projeto requer um ambiente Unix-like (Linux/macOS) ou WSL no Windows, os utilitários de compilação padrão (`gcc`, `make`), as ferramentas de sistema (`grep`) e a biblioteca de desenvolvimento **GLib 2.0**.

### Instalar Dependências (Ubuntu/Debian)
```bash
sudo apt update
sudo apt install build-essential libglib2.0-dev

```

---

## 🚀 Como Executar o Projeto

Garante que tens uma pasta chamada `tmp/` na raiz do projeto (onde serão gerados os FIFOs) e uma pasta para os documentos indexados (ex: `storage/`).

### 1. Compilar o Projeto

Podes compilar utilizando o compilador `gcc` incluindo as flags da `glib-2.0`:

```bash
gcc src/dserver.c src/index_manager.c src/file.c src/query_manager.c src/parser.c $(pkg-config --cflags --libs glib-2.0) -Iinclude -o dserver

gcc src/dclient.c -Iinclude -o dclient

```

### 2. Iniciar o Servidor

O servidor aceita como argumentos a pasta de armazenamento dos ficheiros e o tamanho máximo da cache em memória:

```bash
# Formato: ./dserver <pasta_documentos> <tamanho_cache>
./dserver storage 5

```

### 3. Executar o Cliente (Enviar Comandos)

Num outro terminal, podes interagir com o servidor utilizando o executável `dclient`:

* **Anexar/Indexar um Ficheiro:**
```bash
./dclient -a "Titulo do Livro" "Autor Exemplo" 2026 "storage/documento1.txt"

```


* **Consultar Metadados de um Ficheiro (por ID):**
```bash
./dclient -c 1

```


* **Contar Linhas com uma Palavra-Chave num Ficheiro:**
```bash
./dclient -l 1 "engenharia"

```


* **Pesquisar Ficheiros concorrentemente usando N processos:**
```bash
# Procura a palavra "computador" usando 4 processos paralelos
./dclient -s "computador" 4

```


* **Remover Ficheiro do Sistema:**
```bash
./dclient -d 1

```
