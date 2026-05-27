# Sistema Automático de Assistência Automotiva

Este repositório apresenta o desenvolvimento de um **sistema embarcado para assistência automotiva**, com foco na **detecção e prevenção de acidentes**. O projeto utiliza sensores, comunicação IoT e notificações em tempo real para identificar situações de risco durante o uso do veículo.

## Sobre o Projeto

O sistema foi desenvolvido como um protótipo embarcado capaz de monitorar condições relacionadas à segurança veicular. A solução integra sensores ultrassônicos, acelerômetro e giroscópio, permitindo detectar eventos como frenagens bruscas, desvios laterais, inclinações acentuadas e possíveis situações de risco.

O gerenciamento das tarefas do sistema foi realizado com o uso do **FreeRTOS**, garantindo melhor organização, controle e resposta em tempo real das funcionalidades embarcadas.

## Objetivo

Desenvolver uma solução de baixo custo e alta eficiência para auxiliar na segurança automotiva, utilizando sistemas embarcados e tecnologias de Internet das Coisas para monitoramento, análise e envio de alertas em tempo real.

## Funcionalidades

- Detecção de obstáculos por sensores ultrassônicos;
- Monitoramento de movimentos do veículo com acelerômetro e giroscópio;
- Identificação de frenagens bruscas;
- Detecção de desvios laterais;
- Análise de inclinações acentuadas;
- Gerenciamento das tarefas com FreeRTOS;
- Comunicação dos dados via protocolo MQTT;
- Envio de notificações em tempo real pelo Telegram;
- Monitoramento de situações críticas relacionadas à segurança veicular.

## Tecnologias Utilizadas

- Sistemas embarcados;
- Linguagem C/C++;
- FreeRTOS;
- Sensores ultrassônicos;
- Acelerômetro e giroscópio;
- Protocolo MQTT;
- Internet das Coisas, IoT;
- Telegram Bot;
- Microcontrolador com conectividade para comunicação remota.

## Arquitetura do Sistema

O sistema é composto por sensores responsáveis pela coleta de dados do ambiente e do movimento do veículo. Esses dados são processados pelo microcontrolador, que executa tarefas organizadas pelo FreeRTOS.

Quando uma situação de risco é identificada, o sistema realiza o envio das informações por meio do protocolo MQTT e aciona notificações em tempo real pelo aplicativo Telegram.

## Etapas de Desenvolvimento

O desenvolvimento do projeto envolveu as seguintes etapas:

- Definição da proposta de assistência automotiva;
- Integração dos sensores ultrassônicos;
- Integração do acelerômetro e giroscópio;
- Implementação das tarefas com FreeRTOS;
- Desenvolvimento da lógica de detecção de risco;
- Configuração da comunicação via MQTT;
- Integração com notificações via Telegram;
- Realização de testes funcionais;
- Validação do tempo de resposta e da taxa de acerto do sistema.

## Resultados

Os testes realizados demonstraram a eficácia da solução proposta, com taxas de acerto superiores a 85% na identificação de situações de risco. O sistema também apresentou tempo de resposta adequado para aplicações críticas voltadas à segurança veicular.

Os resultados indicam a viabilidade de integrar sistemas embarcados, sensores e tecnologias de Internet das Coisas em aplicações automotivas, contribuindo para o desenvolvimento de soluções acessíveis, eficientes e voltadas à mobilidade inteligente.

## Minha Atuação no Projeto

Atuei no desenvolvimento do sistema embarcado, participando da integração de sensores, implementação da lógica de detecção de risco, comunicação IoT e testes do protótipo.

Minhas principais contribuições incluíram:

- Desenvolvimento de firmware para sistemas embarcados;
- Integração de sensores ultrassônicos, acelerômetro e giroscópio;
- Implementação de tarefas com FreeRTOS;
- Configuração da comunicação MQTT;
- Integração com notificações via Telegram;
- Testes e validação do funcionamento do sistema;
- Contribuição no desenvolvimento de uma solução aplicada à segurança automotiva.

## Aplicações

Este projeto pode ser aplicado em estudos e protótipos voltados para:

- Segurança veicular;
- Mobilidade inteligente;
- Sistemas de assistência ao motorista;
- Monitoramento automotivo;
- Internet das Coisas aplicada a veículos;
- Prevenção de acidentes com sistemas embarcados.

## Possíveis Melhorias Futuras

- Integração com GPS para envio da localização em situações de emergência;
- Criação de dashboard para visualização dos dados em tempo real;
- Uso de inteligência artificial para análise preditiva de riscos;
- Otimização do consumo energético;
- Testes em ambiente veicular real;
- Desenvolvimento de uma versão compacta do hardware;
- Integração com aplicativo mobile.

## Status do Projeto

Protótipo funcional desenvolvido e validado em ambiente de testes.
