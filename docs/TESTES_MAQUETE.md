# Roteiro de testes da maquete

Registre data, versão, alimentação, posição dos sensores, resultado observado e aprovação/reprovação. Nenhum resultado abaixo está presumido.

1. Desenergize e confira montagem existente, polaridade, alimentação, terra comum, proteção ECHO e continuidade conforme esquema e mapa GPIO. Não altere a PCB.
2. Energize e observe o autoteste; confira individualmente vermelho, amarelo, verde e os segmentos. Registre segmentos apagados ou trocados.
3. Sem sensores ativos, cronometre pelo menos três ciclos: verde 10 s, amarelo 3 s e vermelho 10 s. Compare display e painel; valores acima de 9 devem mostrar 9 no display e painel.
4. Verifique o buzzer no vermelho e a aceleração dos bipes nos últimos 3 s; confirme silêncio nas demais fases e no modo manual.
5. Teste o botão com toques curtos e longos: um toque estável deve gerar um pedido; com verde ainda abaixo de 4 s, não deve ocorrer transição antes desse mínimo. Teste pedido depois de 4 s e durante a extensão.
6. Com objeto alinhado no ultrassom, compare distâncias conhecidas e painel. Aproxime até 10 cm e recue devagar passando por 13 cm; repita próximo dos limiares. Cubra ou desoriente o sensor e confirme indicação sem eco, sem valor zero. Teste diferentes ângulos e superfícies.
7. Ajuste o potenciômetro do IR e passe carrinhos em várias velocidades e posições. Confira uma contagem por entrada, ausência de contagem repetida com carrinho parado e nova contagem após retirada e retorno. Estime a menor passagem detectável.
8. Faça uma detecção US e uma passagem IR separadamente durante o verde; afaste o carro e cronometre até 15 s. Vários eventos no mesmo ciclo não devem ultrapassar 15 s. Repita com pedido de pedestre e confirme prioridade após mínimo de verde. Veja se ciclo seguinte começa sem extensão antiga.
9. Conecte ao ponto de acesso, abra o endereço exibido na serial e confira distância, presença, IR, contagem, extensão, pedido, fase e dígito. Exercite controles manual, automático, emergência e configuração de tempos; confira o Bluetooth com os comandos A/V/M/R/P/E/S.
10. Repita com reinicialização, sem rede externa, e faça registro das limitações encontradas. Não confunda compilação bem-sucedida com ensaio da placa.
