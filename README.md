# [Música á ponta dos dedos]

> [«Um objeto que reproduz música quando se coloca um dedo no scanner de impressões digitais, para associar uma música a essa impressão digital»]

![Fotografia principal do protótipo](media/foto-principal.jpg)

**Dupla:** Luna Oliveira Pascoal · Laura Catalino Santos\
**Turma:** TL\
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
1 cabo groove com 4 cabos macho;
1 par de auscultadores com fio.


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

Após criármos o conceito, o código e colocarmos o arduino a funcionar, criamos também uma pequena caixa para deixar tudo mais organizado e simular como o nosso objeto poderia ser apresentado numa esposição por exemplo.

![Caixa com o Arduino lá dentro](media/prototipo-interior-arduino.jpg)


## b) Referências

- **[Yoon Chung Han/ Digiti Sonus](https://moxi.org/exhibit/digiti-sonus/)** — Exploração deste projeto como influência principal para a nossa ideia, utiliza a leitura das impressões e analisa as mesma retirando dados das mesmas para criar espectogramas.
Com isto retirámos a ideia da ligação do uso do scanner de impressões digitais com o conceito inicial do uso da música.
- **[LNADoesAudioStuff / Fingerprint Instrument](https://www.youtube.com/shorts/_q9NUji7xJM)** — A possibilidade do uso do leitor de impressões digitais e de as impressões digitais ficarem guardadas numa bibloteca, sendo reconhecidas.
- **[digiiash / Arduino mp3 player](https://www.youtube.com/shorts/Iz3m3rmpWCU)** — Materiais que foram usados (sem a parte do fingerprint scanner, mais adaptado á ideia inicial)
- **[Pulse Index — Rafael Lozano-Hemmer (2010)](https://www.lozano-hemmer.com/pulse_index.php?utm_source)** — Esta instalação regista as impressões digitais e os batimentos cardíacos dos participantes, transformando os seus próprios dados numa exposição interativa.


![Referência visual: Yoon Chung Han, Digiti Sonus](media/referencia-instalacao-impressoes-digitais.jpg)


## c) Inputs / Outputs

### Componentes

| Componente | Quantidade | Função no projeto | Input / Output |
|------------|-----------:|-------------------|----------------|
| Arduino UNO | 1 | Microcontrolador (MCU) | — |
| Shield Ada fruit MP3 | 1 | Lê os ficheiros do cartão e converte-os em som | Output |
| Leitor de impressões digitais UART | 1 | Lê e reconhece as impressões digitais | Input |
| Cabo de Ligação Grove com 4 pinos e Cabo USB R3 | 1,1 | Ligações e alimentação | — |
| Auscultadores de ouvido | 1 |	Meio para ouvir a música reproduzida | Output |
| Cartão micro sd 32 GB	| 1 | Guarda os ficheiros MP3 (as 15 músicas) | — |


- **Sketch p5.js:** [https://github.com/lunaoliveirapascoal05/Arduino_Laura_Luna]
- **GitHub Pages:** [link para a página]

## Esquema do circuito


![Esquema do circuito](media/esquema-de-ligacoes.jpg)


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
Dentro do nosso projeto, a calibração não se aplica por não haver sensores com valores a calibrar. O leitor de impressões digitais faz a decisão de reconhecer a impressão digital e associar o número aleatóriamente.

### Código

O código está em [`src/main.cpp`](src/main.cpp) (projeto PlatformIO) e está comentado.

## e) Referências técnicas

- **[Adafruit shield site oficial](https://learn.adafruit.com/adafruit-music-maker-shield-vs1053-mp3-wav-wave-ogg-vorbis-player)** — Site do shield usado para entender como funciona, as possibilidades, e uso da library da mesma
- **[Just Baselmans / 3 opções para reproduzir áudio no Arduino](https://www.youtube.com/watch?v=UN9XPWHamHwr)** — Opções de reprodução de áudio e estudo da lógica do arduino
- **[BMonster Laboratory / Crie um tocador de música Arduino usando um shield de MP3 Sparkfun - Um tutorial para iniciante](https://www.youtube.com/watch?v=ERwS_yn8ClY)** — Montagem do Arduino 


## Registo do protótipo

[Fotografias do protótipo e vídeo de demonstração (máx. 60 s).]

![Protótipo em uso](media/interacao-duas-maos.jpg)

![Dedo no sensor](media/interacao-dedo-no-sensor.jpg)

![Protótipo visto de cima](media/prototipo-vista-de-cima.jpg)

![Ligações entre o sensor e a shield](media/montagem-ligacoes-vista-de-cima.jpg)

![Teste do sensor](media/montagem-teste-do-sensor.jpg)

**Vídeo de demonstração a funcionar:** [https://youtube.com/shorts/N-s2b2-GKKQ]

## Processo

- **Iteração 1:** A ideia inicial era um MP3 clássico, mas com um design exterior diferente, com butões para pausar, tocaar, trocar de música, mas percebemos que não se encaixava bem na proposta de trabalho.
- **Iteração 2:** Depois pensámos em adaptar este projeto juntando um scanner de impressões digitais, colocando o dedo apenas para trocar a música, mas mesmo assim achámos que não seria o ideal.
- **Iteração Final:** Passámos a usar o scanner de impressões digitais para associar um dedo a uma música, como se estivesse a associar essa música a essa pessoa. Cada dedo rcebe uma música aleatória, que fica guardada na memória, e o mesmo dedo, colocado corretamente, vai tocar sempre a mesma música.
- **Dificuldades no projeto:** No início tivemos algumas dificuldades pois era a primeira vez que produziamos algo juntando código e arduino (hardware), então testamos mas não tinhamos a bibloteca correta para as músicas, após colocarmos a bibloteca do adafruit, colocámos as músicas com os nomes track000.mp3 de 1 a 15, e depois da escolha de usar o detetor de impressões digitais, tivemos tamb+em de colocar a bibloteca da mesma.
Tentámos simular no Wokwi, mas o simulador não tinha o shield do adafruit nem o leitor de impressões.
Já após o teste de aula que funcionou de maneira correta, vimos que se não colocarmos o dedo de forma direita, ele não deteta bem e dá outra música pois assume que é um novo dedo.
Apesar dos precalsos, o projeto ficou completo e funciona de maneira correta ligado ao hardware.

Este projeto não tem ligação com o projeto (com)FORMA.

## Uso de IA

Usámos o Claude como apoio para escrever e corrigir o código, e para ajudar na montagem do arduino e perceber quais as ligações dos cabos adaptado á nossa ideia.

Prompts:
-Ajuda me a criar um código para arduino que permita associar uma impressão digital a uma música aleatória dentro desta lista (print das músicas nos ficheiros do cartão microsd)
-Como faço para que, quando uma impressão digital que já tenha sido registada, quando volta a ser colocada no leitor, volte a ser reproduzir a mesma música
-Explica me passo a passo de que forma devo encaixar os diferentes componentes, estes sendo: Arduino UNO, Shield da Ada fruit MP3 music maker, cartão micro SD, leitor de impressões digitais UART, cabo de Ligação Grove jumper/macho, auscultadores de ouvido, cabo USB R3.

---

## Como reproduzir este projeto

1. Clonar o repositório e abri-lo no VSCode com a extensão **PlatformIO** (**PIO Home → Projects → Add Existing**).
2. Montar o circuito segundo o [esquema](#esquema-do-circuito).
3. Ligar o Arduino por USB e fazer **Upload**.

Guia completo: [Computação Física com Arduino](https://hacktoimprove.com/classes/Recursos/ComputacaoFisicaArduino/)