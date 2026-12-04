# Guarda-Roupa IA

Aplicativo desktop para catalogar roupas com ajuda do Gemini, visualizar a câmera e encontrar combinações adequadas ao clima. Os registros ficam em um banco SQLite local.

## Requisitos

- Python 3.10 ou superior
- Tkinter
- Webcam, opcional
- Arduino conectado por USB, opcional
- Chave de API do Google Gemini para analisar roupas e gerar combinações

No Debian ou Ubuntu, instale o Tkinter caso ainda não esteja disponível:

```bash
sudo apt install python3-tk
```

## Instalação

Na raiz do projeto, crie e ative um ambiente virtual e instale as dependências:

```bash
python3 -m venv .venv
source .venv/bin/activate
pip install -r requirements.txt
```

Configure a chave do Gemini no arquivo `.env` na raiz do projeto:

```env
GEMINI_API_KEY=sua_chave_de_api
```

Também é aceita a variável `GOOGLE_API_KEY`. Não publique chaves de API no repositório.

## Como executar

Com o ambiente virtual ativado:

```bash
python -m projeto_morf
```

O aplicativo tenta iniciar a webcam padrão (índice 0) automaticamente. Sem câmera, a interface ainda abre, mas a captura de imagens não estará disponível.

## Arduino (opcional)

O firmware está em `esp32/arduino_button.ino`. Ele usa o pino 13 com `INPUT_PULLUP` e comunicação serial a 115200 baud. A aplicação procura a porta `/dev/ttyACM0` por padrão; configure outra porta com `ARDUINO_PORT` e outra velocidade com `ARDUINO_BAUD`.

**Nota:** atualmente, o firmware envia `EVENTO: BOTAO_CLICADO`, mas a aplicação espera receber `CAPTURE`. Para o botão disparar a captura, os dois lados precisam usar a mesma mensagem serial.

## Dados locais

- O banco SQLite é criado em `DataBase/clothes.db` na primeira execução.
- Fotos analisadas são armazenadas em `projeto_morf/static/uploads/`.
- A análise por IA e as sugestões de combinação precisam de uma chave Gemini configurada.
