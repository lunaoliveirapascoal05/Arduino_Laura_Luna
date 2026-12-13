# Música à ponta dos dedos

> «Um objeto que reproduz música quando se coloca um dedo no scanner de impressões digitais, para associar uma música a essa impressão digital»

![Protótipo Acabado](media/foto-principal.jpg)

**Dupla:** Luna Oliveira Pascoal · Laura Catalino dos Santos\
**Turma:** TL\
**Design de Inovação · Exercício Final de Computação Física · ESELx 2026/27**

---

## a) Conceito / Motivação

Este projeto consiste no desenvolvimento de um MP3 interativo que utiliza um sensor de impressão digital como forma de ativação e seleção de música.
O funcionamento do MP3 baseia-se na leitura da impressão digital do utilizador. Sempre que alguém coloca o dedo no sensor, ele seleciona uma música do cartão micro SD que é reproduzida através dos auscultadores ligados ao leitor.

Cada pessoa possui uma impressão digital única, que funciona como uma característica de identificação pessoal. Através deste projeto, pretende-se explorar a possibilidade de transformar essa característica física numa experiência sonora.
O principal propósito é criar um objeto intuitivo e interativo que aproxime a tecnologia do corpo humano, explorando a relação entre identidade, individualidade e música.


![Protótipo com caixa](media/prototipo-interior-arduino.jpg)


## b) Referências

- **[Yoon Chung Han/ Digiti Sonus](https://moxi.org/exhibit/digiti-sonus/)** — Exploração deste projeto como influência principal para a nossa ideia, utiliza a leitura das impressões e analisa as mesmas retirando dados das mesmas para criar espectrogramas.
Com isto retirámos a ideia da ligação do uso do scanner de impressões digitais com o conceito inicial do uso da música.
- **[LNADoesAudioStuff / Fingerprint Instrument](https://www.youtube.com/shorts/_q9NUji7xJM)** — A possibilidade do uso do leitor de impressões digitais e de as impressões digitais ficarem guardadas numa biblioteca, sendo reconhecidas.
- **[digiiash / Arduino mp3 player](https://www.youtube.com/shorts/Iz3m3rmpWCU)** — Materiais que foram usados (sem a parte do fingerprint scanner, mais adaptado à ideia inicial)
- **[Pulse Index — Rafael Lozano-Hemmer (2010)](https://www.lozano-hemmer.com/pulse_index.php?utm_source)** — Esta instalação regista as impressões digitais e os batimentos cardíacos dos participantes, transformando os seus próprios dados numa exposição interativa. Retirámos a ideia de usar a impressão digital como identidade de cada pessoa, que fica registada e é transformada numa experiência individual.


![Referência visual: Yoon Chung Han, Digiti Sonus](media/referencia-instalacao-impressoes-digitais.jpg)


## c) Inputs / Outputs

### Componentes

| Componente | Quantidade | Função no projeto | Input / Output |
|------------|-----------:|-------------------|----------------|
| Arduino UNO | 1 | Microcontrolador (MCU) | — |
| Shield Adafruit MP3 | 1 | Lê os ficheiros do cartão e converte-os em som | Output |
| Leitor de impressões digitais UART | 1 | Lê e reconhece as impressões digitais | Input |
| Cabo de Ligação Grove com 4 pinos e Cabo USB R3 | 1,1 | Ligações e alimentação | — |
| Auscultadores de ouvido | 1 |	Meio para ouvir a música reproduzida | Output |
| Cartão microSD 32 GB	| 1 | Guarda os ficheiros MP3 (as 15 músicas) | — |


- **Repositório GitHub** [Arduino_Laura_Luna](https://github.com/lunaoliveirapascoal05/Arduino_Laura_Luna)

- **GitHub Pages** [Música à ponta dos dedos](https://lunaoliveirapascoal05.github.io/Arduino_Laura_Luna/)


## Esquema do circuito

![Tinkercad- Esquema de circuito](media/esquema-de-ligacoes.jpg)


## d) MCU + Algoritmo

### Como funciona

No setup() o código corre uma vez ao ligar, quando o arduino é ligado, ele inicia o gerador de números, o pino A0 não está ligado a nada, é lido apenas para obtermos o valor aleatório das músicas para que não esteja sempre a sortear a mesma sequência de músicas.

Após isso, ele liga o leitor de música (Adafruit shield), lê o cartão microSD e define um volume.

Por fim liga o leitor de impressões digitais.
A cada volta do loop(), ele faz a pergunta, "está algum dedo pousado no leitor de impressões digitais?", se estiver ele toca a música que foi escolhida aleatóriamente, e quando o dedo é retirado, ele reconhece e pára a música. Quando ele está parado (sem dedo em cima do leitor), e ele reconhece um dedo que já foi previamente detetado, ele devolve o número que foi anteriormente atribuído de 1 a 15 (quantidade de músicas no cartão microSD).

Quando estas 15 vagas são preenchidas, o dedo novo volta à vaga 1 e substitui o dedo que foi registado há mais tempo.

Com isto, com o dedo colocado corretamente, o arduino consulta a memória e se a impressão já tiver sido detetada toca sempre a mesma música.


```
SE existir um dedo no sensor
ENTÃO
    LER a impressão digital
    IDENTIFICAR o utilizador
     SE a impressão já está registada
        USAR o número que lhe foi atribuído
     SENÃO
        REGISTAR a impressão com o próximo número livre (1 a 15)
    SELECIONAR a música correspondente
       SE ainda não tiver música associada
         SORTEAR uma música e GUARDAR na memória 
    REPRODUZIR a música

SENÃO
    PARAR a reprodução da música
    AGUARDAR por um novo dedo no sensor

REPETIR o ciclo
```

### Calibração

Dentro do nosso projeto, a calibração não se aplica por não haver sensores com valores a calibrar. O leitor de impressões digitais faz a decisão de reconhecer a impressão digital e associar o número aleatoriamente.

### Código

O código está em [`src/main.cpp`](src/main.cpp) (projeto PlatformIO) e está comentado.

## e) Referências técnicas

- **[Adafruit Music Maker Shield — guia oficial](https://learn.adafruit.com/adafruit-music-maker-shield-vs1053-mp3-wav-wave-ogg-vorbis-player)** — Aproveitámos a biblioteca Adafruit, os pinos do shield e as regras para os ficheiros do cartão (nomes `track001.mp3` a `track015.mp3`) para ler e reproduzir as músicas de maneira correta.
- **[Biblioteca Adafruit Fingerprint Sensor](https://github.com/adafruit/Adafruit-Fingerprint-Sensor-Library)** — Aproveitámos as funções para ler o dedo, procurar a impressão na memória do leitor e registar impressões novas.
- **[Just Baselmans / 3 opções para reproduzir áudio no Arduino](https://www.youtube.com/watch?v=UN9XPWHamHw)** - Comparação entre módulos de áudio para escolher o shield, que já traz leitor de cartão e descodificador de MP3.
- **[BMonster Laboratory / Crie um tocador de música Arduino usando um shield de MP3 Sparkfun - Um tutorial para iniciante](https://www.youtube.com/watch?v=ERwS_yn8ClY)** — Aproveitámos a montagem do shield com o Arduino e o teste inicial de reprodução de música.


## Registo do protótipo

![Protótipo em uso](media/interacao-duas-maos.jpg)

![Protótipo em uso](media/interacao-dedo-no-sensor.jpg)

![Protótipo visto de cima](media/prototipo-vista-de-cima.jpg)

![Ligações arduino](media/montagem-ligacoes-vista-de-cima.jpg)

![Ligações arduino](media/montagem-teste-do-sensor.jpg)

**Vídeo de demonstração a funcionar:** [Ver no YouTube](https://youtube.com/shorts/N-s2b2-GKKQ)


## Processo

- **Iteração 1:** A ideia inicial era um MP3 clássico, mas com um design exterior diferente, com botões para pausar, tocar, trocar de música, mas percebemos que não se encaixava bem na proposta de trabalho.
- **Iteração 2:** Depois pensámos em adaptar este projeto juntando um scanner de impressões digitais, colocando o dedo apenas para trocar a música, mas mesmo assim achámos que não seria o ideal.
- **Iteração Final:** Passámos a usar o scanner de impressões digitais para associar um dedo a uma música, como se estivesse a associar essa música a essa pessoa. Cada dedo recebe uma música aleatória, que fica guardada na memória, e o mesmo dedo, colocado corretamente, vai tocar sempre a mesma música.
- **Dificuldades no projeto:** No início tivemos algumas dificuldades pois era a primeira vez que produzíamos algo juntando código e arduino (hardware), então testámos mas não tínhamos a biblioteca correta para as músicas, após colocarmos a biblioteca do adafruit, colocámos as músicas com os nomes track001.mp3 a track015.mp3, e depois da escolha de usar o detetor de impressões digitais, tivemos também de colocar a biblioteca da mesma.
Tentámos simular no Wokwi, mas o simulador não tinha o shield do adafruit nem o leitor de impressões.
Já após o teste de aula que funcionou de maneira correta, vimos que se não colocarmos o dedo de forma direita, ele não deteta bem e dá outra música pois assume que é um novo dedo.
Apesar dos percalços, o projeto ficou completo e funciona de maneira correta ligado ao hardware.

Este projeto não tem ligação com o projeto (com)FORMA.

## Materiais usados
- 1 placa Uno;
- 1 shield Adafruit MP3;
- 1 sensor de impressão digital;
- 1 cartão microSD com 15 músicas;
- 1 cabo USB R3; 
- 1 cabo grove com 4 pinos macho;
- 1 par de auscultadores com fio.


## Montagem 
1. Encaixar a placa Adafruit Music Maker sobre o Arduino Uno, alinhando cuidadosamente todos os pinos.
2. Inserir o cartão microSD na ranhura da placa Music Maker.
3. Ligar os auscultadores à entrada de áudio da placa Music Maker.
4. Ligar a ficha branca do cabo do sensor à entrada correspondente na placa do leitor de impressões digitais.
5. Ligar os fios da outra extremidade às entradas da placa Music Maker, respeitando as seguintes ligações:
- Fio preto → Entrada GND;
- Fio vermelho → Entrada 5V;
- Fio amarelo → Entrada 2;
- Fio branco → Entrada 5.
6. Ligar o Arduino ao computador através do cabo USB.

Após criarmos o conceito, o código e colocarmos o arduino a funcionar, fizemos também uma pequena caixa de papelão para deixar tudo mais organizado e simular como o nosso objeto poderia ser apresentado, por exemplo, numa exposição artística.


## Uso de IA

Usámos o Claude como apoio para escrever e corrigir o código, e para ajudar na montagem do arduino e perceber quais as ligações dos cabos adaptado à nossa ideia.

Prompts:
- Ajuda-me a criar um código para arduino que permita associar uma impressão digital a uma música aleatória dentro desta lista (print das músicas nos ficheiros do cartão microsd)
- Como faço para que, quando uma impressão digital que já tenha sido registada, quando volta a ser colocada no leitor, volte a reproduzir a mesma música
- Explica-me passo a passo de que forma devo encaixar os diferentes componentes, estes sendo: Arduino UNO, Shield da Adafruit MP3 music maker, cartão microSD, leitor de impressões digitais UART, cabo de Ligação Grove jumper/macho, auscultadores de ouvido, cabo USB R3.

---

## Como reproduzir este projeto

1. Clonar o repositório e abri-lo no VSCode com a extensão **PlatformIO** (**PIO Home → Projects → Add Existing**).
2. Montar o circuito segundo o [esquema](#esquema-do-circuito).
3. Ligar o Arduino por USB e fazer **Upload**.

Guia completo: [Computação Física com Arduino](https://hacktoimprove.com/classes/Recursos/ComputacaoFisicaArduino/)