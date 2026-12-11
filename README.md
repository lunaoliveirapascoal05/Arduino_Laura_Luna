# [Nome do projeto]

> [«Um objeto que reproduz música quando se coloca um dedo no scanner de impressões digitais, para associar uma música a essa impressão digital»]

![Fotografia principal do protótipo](media/foto-principal.jpg)

**Dupla:** Luna Oliveira Pascoal · Laura Catalino Santos\
**Turma:** [TL]\
**Design de Inovação · Exercício Final de Computação Física · ESELx 2026/27**

---

## a) Conceito / Motivação

Este projeto consiste no desenvolvimento de um MP3 interativo que utiliza um sensor de impressão digital como forma de ativação e seleção de música.
O funcionamento do MP3 baseia-se na leitura da impressão digital do utilizador. Sempre que alguém coloca o dedo no sensor, ele seleciona uma música do cartão micro SD que é reproduzida através dos auscultadores ligados ao leitor.

Cada pessoa possui uma impressão digital única, que funciona como uma característica de identificação pessoal. Através deste projeto, pretende-se explorar a possibilidade de transformar essa característica física numa experiência sonora.
O principal propósito é criar um objeto intuitivo e interativo que aproxime a tecnologia do corpo humano, explorando a relação entre identidade, individualidade e música.


## Materiais necessários
1 placa Uno;
1 shield Adafruit MP3;
1 sensor de impressão digital;
1 cartão microSD com 15 músicas;
1 cabo USB R3; 
1 cabo groove com 4 cabos macho
1 par de auscultadores com fio


## Montagem 
Encaixar a placa Adafruit Music Maker sobre o Arduino Uno, alinhando cuidadosamente todos os pinos.
Inserir o cartão microSD na ranhura da placa Music Maker.
Ligar os auscultadores à entrada de áudio da placa Music Maker.
Ligar a ficha branca do cabo do sensor à entrada correspondente na placa do leitor de impressões digitais.
Ligar os fios da outra extremidade às entradas da placa Music Maker, respeitando as seguintes ligações:
Fio preto → Entrada GND;
Fio vermelho → Entrada 5V;
Fio amarelo → Entrada 2;
Fio branco → Entrada 5.
Ligar o Arduino ao computador através do cabo USB.


## b) Referências

[Referências conceptuais, artísticas e de design que sustentam o conceito. Para cada uma: link ou imagem + uma frase sobre o que se retira dela.]

- **[Autor / título da obra](https://link)** — [o que se retira desta referência]
- **[Autor / título da obra](https://link)** — [o que se retira desta referência]

![Referência visual](media/referencia-01.jpg)

## c) Inputs / Outputs

### Componentes

| Componente | Quantidade | Função no projeto | Input / Output |
|------------|-----------:|-------------------|----------------|
| Arduino UNO | 1 | Microcontrolador (MCU) | — |
| Placa Ada fruit MP3 shield | 1 |	[o que sente]	Input
| Leitor de impressões digitais	| 1 | Lê impressões digitais	Output
| Cabo de Ligação Grove com 4 pinos e Cabo USB R3 | 1,1 | Ligações e alimentação | — |
| Auscultadores de ouvido | 1 |	Meio para ouvir a música reproduzida | — |
| Cartão micro sd 32 GB	| 1 | Guarda os ficheiros MP3 (as 15 músicas) | — |


- **Sketch p5.js:** [https://github.com/lunaoliveirapascoal05/Arduino_Laura_Luna]
- **GitHub Pages:** [link para a página]

## Esquema do circuito

[Esquema desenhado (Tinkercad, Fritzing ou à mão) e/ou fotografia legível da montagem. Indicar os pinos usados.]

![Esquema do circuito](media/esquema.png)

| Pino do Arduino | Ligado a |
|-----------------|----------|
| [A0] | [sinal do LDR] |
| [13] | [LED] |
| 5V / GND | [alimentação] |

## d) MCU + Algoritmo

### Como funciona

No setup() o código corre uma vez ao ligar, quando o arduino é ligado, ele inicia o gerador de números, o pino A0 não está ligado a nada, é lido apenas para obtermos o valor aleatório das músicas para que não esteja sempre a sortear a mesma sequência de músicas.
Após isso, ele liga o leitor de música (Adafruit shield), lê o cartão microsd e define um volume.
Por fim liga o leitor de impressões digitais.
A cada volta do loop(), o arduino faz a pergunta "está algum dedo pousado no leitor de impressóes digitais?", se estiver ele toca a música que foi escolhida aleatóriamente, e quando o dedo é retirado, ele reconhece e pára a música. Quando ele está parado (sem dedo em cima do leitor), e ele reconhece um dedo que já foi previamente detetado, ele devolve o número que foi anteriormente atribuído de 1 a 15 (quantidade de músicas no cartão microsd).
Quando estas 15 vagas são preenchidas, a vaga 1 é substituída pela impressão digital que foi usada mais recentemente.

Com isto, com o dedo colocado corretamente, o arduino consulta a memória e se a impressão já tiver sido detetada tocar sempre a mesma música.


```SE existir um dedo no sensor
ENTÃO
    LER a impressão digital
    IDENTIFICAR o utilizador
    SELECIONAR a música correspondente
    REPRODUZIR a música

SENÃO
    PARAR a reprodução da música
    AGUARDAR por um novo dedo no sensor

REPETIR o ciclo
```

### Calibração

[Valores lidos no Serial Monitor e limiares escolhidos.]

| Situação | Valor lido |
|----------|-----------:|
| [ex.: luz ambiente] | [ ] |
| [ex.: sensor tapado] | [ ] |
| **Limiar escolhido** | **[ ]** |

### Código

O código está em [`src/main.cpp`](src/main.cpp) (projeto PlatformIO) e está comentado.

## e) Referências técnicas

[Outros projetos e soluções semelhantes, tutoriais e documentação usados. Para cada um: link + o que foi aproveitado.]

- **[Título do tutorial / projeto](https://link)** — [o que foi aproveitado: circuito, parte do código, biblioteca…]
- **[Título do tutorial / projeto](https://link)** — [o que foi aproveitado]

## Registo do protótipo

[Fotografias do protótipo e vídeo de demonstração (máx. 60 s).]

![Protótipo em uso](media/prototipo-01.jpg)

**Vídeo:** [link para YouTube / Vimeo, ou ficheiro em `media/`]

## Processo

[Dificuldades, iterações e decisões: o que não funcionou à primeira, o que mudou e porquê. Possível articulação com o projeto (com)FORMA.]

- **Iteração 1:** [ ]
- **Iteração 2:** [ ]

## Uso de IA

[Que ferramentas de IA foram usadas (ChatGPT, Claude, Copilot…) e para quê. Indicar que partes do código ou do texto foram geradas ou assistidas. Se não foi usada, escrever «Não foi usada IA».]  Claude 

---

## Como reproduzir este projeto

1. Clonar o repositório e abri-lo no VSCode com a extensão **PlatformIO** (**PIO Home → Projects → Add Existing**).
2. Montar o circuito segundo o [esquema](#esquema-do-circuito).
3. Ligar o Arduino por USB e fazer **Upload**.
4. Abrir o **Serial Monitor** (9600 baud) para ver os valores lidos.

Guia completo: [Computação Física com Arduino](https://hacktoimprove.com/classes/Recursos/ComputacaoFisicaArduino/)