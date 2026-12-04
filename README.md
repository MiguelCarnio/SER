# Guarda-Roupa IA

Aplicativo desktop para catalogar roupas com ajuda do Gemini, visualizar a câmera e encontrar combinações adequadas ao clima. Os registros ficam em um banco SQLite local.

## O que o aplicativo faz

- Mostra o vídeo da webcam e permite fotografar uma peça.
- Usa o Gemini para identificar atributos da roupa e salvá-la no guarda-roupa.
- Sugere uma combinação com outra peça cadastrada, considerando o clima.
- Guarda os registros em SQLite e as fotos em disco.
- Pode receber um comando de captura por Arduino; câmera e Arduino são opcionais.

## Requisitos

- Python 3.10 ou superior.
- Tkinter, incluído em muitas instalações do Python. No Linux, pode precisar ser instalado separadamente.
- Conexão com a internet e chave Gemini para analisar roupas e pedir combinações à IA.
- Webcam e Arduino são opcionais.

As dependências Python do projeto estão listadas em `requirements.txt`: `google-genai`, `pillow`, `python-dotenv`, `opencv-python` e `pyserial`. Elas serão instaladas no passo de `pip install` abaixo.

## Baixar o projeto

Se ainda não tiver os arquivos do projeto, instale o Git ([Windows](https://git-scm.com/download/win), [macOS](https://git-scm.com/download/mac) ou Linux pelo gerenciador de pacotes) e clone o repositório:

```bash
git clone https://github.com/MiguelCarnio/SER.git
cd SER
```

No Windows, esses comandos podem ser executados no PowerShell ou no Git Bash. Se os arquivos já estão no computador, abra o terminal na pasta que contém `requirements.txt` e continue para a instalação do Python.

## Instalação do Python

Baixe uma versão do Python igual ou superior a 3.10:

- **Windows:** [python.org/downloads/windows](https://www.python.org/downloads/windows/). No instalador, marque **Add Python to PATH**.
- **macOS:** [python.org/downloads/macos](https://www.python.org/downloads/macos/). O instalador oficial é recomendado para incluir Tcl/Tk.
- **Linux:** use o gerenciador de pacotes da sua distribuição (os exemplos estão abaixo).

Depois de instalar, abra um terminal novo. Os comandos seguintes devem ser executados a partir da pasta raiz do projeto, onde está `requirements.txt`.

### Windows

No PowerShell, crie e ative um ambiente virtual, atualize o instalador de pacotes e instale as bibliotecas:

```powershell
py -3 -m venv .venv
.venv\Scripts\Activate.ps1
python -m pip install --upgrade pip
python -m pip install -r requirements.txt
```

Se o comando `py` não existir, tente `python -m venv .venv`. O Tkinter costuma vir com o instalador oficial do Python. Se o PowerShell bloquear a ativação do ambiente, pode executar os comandos sem ativá-lo usando `.venv\Scripts\python.exe -m pip install -r requirements.txt` e iniciar com `.venv\Scripts\python.exe -m projeto_morf`.

### macOS

Abra o Terminal e execute:

```bash
python3 -m venv .venv
source .venv/bin/activate
python -m pip install --upgrade pip
python -m pip install -r requirements.txt
```

Se o Tkinter não estiver disponível, instale o Python pelo instalador oficial do [python.org](https://www.python.org/downloads/macos/) e tente novamente.

### Linux

Instale Python, `venv`, `pip` e Tkinter pelo gerenciador de pacotes da distribuição. Exemplos:

```bash
# Debian e Ubuntu
sudo apt update
sudo apt install python3 python3-venv python3-pip python3-tk

# Fedora
sudo dnf install python3 python3-pip python3-tkinter

# Arch Linux
sudo pacman -S python tk

# openSUSE
sudo zypper install python3 python3-pip python3-tk
```

Depois, crie o ambiente virtual e instale as dependências:

```bash
python3 -m venv .venv
source .venv/bin/activate
python -m pip install --upgrade pip
python -m pip install -r requirements.txt
```

Se sua distribuição não tiver um pacote `python3-tk` disponível, procure o pacote Tkinter/Tk da sua distribuição. Não instale as bibliotecas Python com `sudo pip`; use o ambiente virtual.

## Chave do Gemini

Crie uma chave no [Google AI Studio](https://aistudio.google.com/apikey). Na pasta raiz do projeto, crie um arquivo chamado `.env` com um editor de texto e adicione:

```env
GEMINI_API_KEY=sua_chave_de_api
```

O projeto também aceita `GOOGLE_API_KEY`. A chave é necessária para análise de imagens e sugestões da IA; sem ela, a interface pode abrir, mas essas funções não estarão disponíveis. Não compartilhe nem envie o arquivo `.env` ao GitHub.

## Executar

Ative o ambiente virtual, se ainda não estiver ativo, e execute:

```bash
python -m projeto_morf
```

No Windows, também é possível iniciar pelo terminal com:

```powershell
python -m projeto_morf
```

O aplicativo tenta abrir a webcam padrão automaticamente. Se não houver câmera disponível, a interface ainda pode abrir, mas não será possível capturar uma peça.

## Arduino (opcional)

O firmware está em `esp32/arduino_button.ino`. Abra-o no Arduino IDE, selecione a placa e a porta corretas e carregue o sketch. O botão usa o pino 13 com `INPUT_PULLUP`; a comunicação serial está configurada para 115200 baud.

A aplicação usa `/dev/ttyACM0` como porta padrão no Linux. Para selecionar outra porta, configure `ARDUINO_PORT` antes de iniciar. Exemplos:

```powershell
# Windows PowerShell (troque COM3 pela porta exibida no Arduino IDE)
$env:ARDUINO_PORT = "COM3"
python -m projeto_morf
```

```bash
# macOS (troque pelo nome real da porta, por exemplo /dev/cu.usbmodem101)
ARDUINO_PORT=/dev/cu.usbmodem101 python -m projeto_morf

# Linux (troque pela porta real, se diferente do padrão)
ARDUINO_PORT=/dev/ttyACM0 python -m projeto_morf
```

**Nota:** atualmente, o firmware envia `EVENTO: BOTAO_CLICADO`, mas a aplicação espera receber `CAPTURE`. Para o botão disparar a captura, os dois lados precisam usar a mesma mensagem serial.

No Linux, se a porta serial der erro de permissão, talvez seja necessário adicionar seu usuário ao grupo que dá acesso à porta (geralmente `dialout` no Debian/Ubuntu) e iniciar uma nova sessão. A webcam e o Arduino podem ser testados separadamente; nenhum deles é necessário apenas para abrir a interface.

## Problemas comuns

- **`No module named tkinter`:** instale o Tkinter pelo instalador oficial do Python no Windows/macOS ou pelo gerenciador de pacotes no Linux.
- **`No module named ...`:** confirme que o ambiente virtual está ativado e rode `python -m pip install -r requirements.txt` na raiz do projeto.
- **A IA não analisa a imagem:** confirme que `.env` está na raiz, que contém uma chave válida e que há conexão com a internet.
- **Câmera não encontrada:** feche outros programas que estejam usando a webcam e verifique se o sistema operacional permite acesso à câmera.
- **Arduino não encontrado:** confira a porta selecionada, o cabo USB e se o Arduino IDE/Monitor Serial não está mantendo a porta ocupada.

## Dados locais

- O banco SQLite é criado em `DataBase/clothes.db` na primeira execução.
- Fotos analisadas são armazenadas em `projeto_morf/static/uploads/`.
- A análise por IA e as sugestões de combinação precisam de uma chave Gemini configurada.
