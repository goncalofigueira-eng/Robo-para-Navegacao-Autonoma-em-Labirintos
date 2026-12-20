# MegaBot — Robô para a Navegação Autónoma em Labirintos

Repositório dedicado ao projeto académico desenvolvido no âmbito da unidade curricular de **Projeto Temático em Eletrónica e Instrumentação** da **Licenciatura em Eletrónica e Mecânica Industrial** na **ESTGA / Universidade de Aveiro**, integrado no módulo temático de Instrumentação e Controlo, Eletrónica e Microcontroladores e Sistemas Digitais. Que obteve a classificação de 14 valores.

<img width="1448" height="1086" alt="image" src="https://github.com/user-attachments/assets/af203f89-ed23-431e-a391-d967b2041afc" />


## Autoria e Enquadramento
- **Curso:** Licenciatura em Eletrónica e Mecânica Industrial
- **Autores:** Eduardo Oliveira, Gonçalo Figueira, Juliana Jesus, Miguel Oliveira e Rodrigo Cabral
- **Orientador:** José Manuel Oliveira (com apoio na orientação/enquadramento de Daniel Albuquerque e Valter Silva)
- **Ano Letivo:** 2024/2025
- **Unidade Curricular:** Projeto Temático em Eletrónica e Instrumentação

## O que Aprendi e Competências Desenvolvidas
Este projeto permitiu consolidar e aplicar conhecimentos teóricos e práticos em eletrónica analógica e digital, sistemas embebidos, atuação de motores e prototipagem mecânica:
- **Programação de Microcontroladores em C (XC8 / PIC18F2550):** Configurei registos de E/S (`TRISA`, `TRISB`, `TRISC`, `ADCON1`), módulos PWM (`CCP1` e `CCP2` com `Timer2` e `PR2 = 74`), comunicação série assíncrona (`TXSTA`, `RCSTA`, `BAUDCON`) e lógica de decisão/otimização de trajetos e *line following*.
- **Condicionamento de Sinais e Eletrónica Analógica:** Desenvolvi e testei o circuito de 7 sensores óticos reflexivos **TCRT5000** com comparadores de tensão **LM339-N**, resistências de *pull-up* e potenciómetro de 10 kΩ para regulação do limiar de referência (distinção entre linha preta e fundo branco).
- **Alimentação, Gestão de Bateria e Potência:** Integrei uma bateria Li-Po 3S1P de 11,1 V (2200 mAh) com BMS 3S 20A, regulador linear 7805 para os 5 V da lógica e *driver* de ponte H **L298N** com díodos de proteção e condensador para comandar dois motores DC de 12 V.
- **Modelação 3D e Prototipagem Mecânica:** Modelei peças em SolidEdge para impressão 3D em PLA (respeitando o limite de $20\text{ cm} \times 20\text{ cm}$ de base e 30 cm de altura), adaptei o diâmetro das rodas para assegurar a distância de leitura dos sensores ao solo e resolvi problemas de conversão de unidades (milímetros vs. polegadas) na exportação `.stl`.
- **Integração Modular, Depuração e Validação:** Estruturei o hardware em placas perfuradas modulares interligadas por fichas, utilizei a porta série para *debugging* das leituras e adaptei o foco para uma solução *Line Follower* funcional perante limitações de tempo, reflexão da fita e soldadura.

## Especificações Técnicas do Sistema

### 1. Arquitetura Eletrónica e Controlo
- **Microcontrolador:** Placa *StartUSB for PIC* com **PIC18F2550** (cristal de 20 MHz)
- **Sensorização:** 7 sensores infravermelhos **TCRT5000** (950 nm, distância ideal de ~2,5 mm) condicionados por comparadores **LM339-N** com referência ajustável por potenciómetro de 10 kΩ e *pull-up*
- **Atuação e Potência:**
  - 2 motores DC 12 V (37D Metal Gearmotor, redução 50:1, 180 RPM nominais, 22 kg·mm de torque)
  - *Driver* duplo de ponte H **L298N** com PWM nos pinos `RC2` (`CCP1` / ENA) e `RC1` (`CCP2` / ENB) e controlo de sentido em `RA1`–`RA4`
  - Bateria Li-Po **RC-G30-2200-3S1P** (11,1 V nominais / 12,6 V máx., 2200 mAh) protegida por **BMS-20A-3S-S** e regulador **7805** para o barramento de 5 V

### 2. Mecânica, Pista e Modos de Funcionamento
- **Estrutura e Locomoção:** Chassis elipsoidal-esférico em PLA com tração diferencial (2 rodas tracionadas modificadas até 174 mm de diâmetro para altura adequada dos sensores e 1 roda esférica omnidirecional de apoio)
- **Pista de Ensaios:** Labirinto plano baseado no exemplo regulamentar (25 cm entre centros de interseções e 12,5 cm entre linhas paralelas, com adaptações para 34 mm de largura de linha e $7,4\text{ cm} \times 6,9\text{ cm}$ na meta)
- **Algoritmos e Firmware:** Arquitetura prevista para navegação autónoma (*Left Hand Rule* com aprendizagem e otimização de percurso), com versão *Line Follower* validada através dos sensores 2 e 5 e monitorização via porta série

## Estrutura do Repositório
- `Relatório final.pdf`: Relatório técnico completo do projeto, esquemas elétricos, modelação 3D, códigos e anexos.
- `Codigo/`: Códigos-fonte em C para PIC18F2550 (`Maze Solver` e `Line Follower` / `MegaBot_V0.1`).
- `Hardware_3D/`: Esquemas elétricos no Proteus, peças modeladas/impressas em 3D e documentação de componentes.
- `Media/`: Fotografias dos módulos montados, ensaios na pista e registos em video.
