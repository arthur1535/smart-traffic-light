# Perguntas para a apresentação

1. **Qual a função do ESP32?** Executar a lógica, controlar saídas, ler sensores e fornecer comunicação.

2. **Por que usar máquina de estados?** Cada fase tem saídas e regras de transição explícitas.

3. **Qual a sequência automática?** Verde, amarelo e vermelho, retornando ao verde.

4. **Quais são os tempos padrão?** 10 s de verde, 3 s de amarelo e 10 s de vermelho.

5. **Quando ocorre extensão?** Quando o US detecta presença ou o IR registra uma entrada durante o verde.

6. **Quanto dura a extensão?** No máximo 5 s adicionais por ciclo automático.

7. **Por que memorizá-la?** Para a saída do carro não reduzir abruptamente a duração planejada.

8. **O pedestre tem prioridade?** Sim, após o mínimo de 4 s de verde, a fase pode terminar.

9. **Como funciona o HC-SR04?** Envia ultrassom e mede o tempo do eco refletido.

10. **Por que dividir a distância por dois?** O eco percorre ida e volta.

11. **Qual a fórmula de distância?** d em cm = tempo em µs × 0,0343 / 2.

12. **Qual é o timeout?** 5000 µs, equivalente idealmente a cerca de 85,75 cm.

13. **O que é pulseIn?** Função que mede a duração de um nível no pino, limitada por timeout.

14. **O que indica ausência de eco?** Uma medida indisponível; não é distância zero nem certeza de pista livre.

15. **Qual é o limiar de detecção US?** 10 cm ou menos após filtragem.

16. **Qual o limiar de liberação?** 13 cm ou mais após filtragem.

17. **O que é histerese?** Uso de limiares diferentes de entrada e saída para reduzir oscilações.

18. **Por que filtrar distância?** Para suavizar ruído, com algum atraso de resposta.

19. **Qual a função do IR?** Detectar passagem por um ponto e registrar entradas.

20. **Qual é o nível ativo do IR?** LOW no GPIO13.

21. **Como evitar contagem repetida?** Conta-se somente a transição filtrada de livre para ocupado.

22. **O que é detecção de borda?** Identificação de uma mudança entre dois estados.

23. **Como ajustar o IR?** Pelo potenciômetro do módulo e pela posição na maquete.

24. **O que é antirrepique?** Aceitar uma mudança de botão apenas após estabilidade temporal.

25. **Como funciona millis?** Conta milissegundos desde a inicialização; diferenças controlam intervalos.

26. **A lógica é totalmente sem bloqueio?** Não: pulseIn espera até 5 ms e a inicialização contém esperas.

27. **Por que o display mostra 9 para 10 s?** Um único dígito não representa números maiores que 9; usa-se saturação.

28. **Qual é o tipo de display?** Cátodo comum, com segmentos acionados em HIGH conforme a placa.

29. **Para que serve o buzzer?** Sinalização sonora durante a fase vermelha para veículos.

30. **Como funciona a rede local?** O ESP32 cria um ponto de acesso e serve uma página HTTP.

31. **O que é JSON?** Formato textual estruturado para transportar o estado até o navegador.

32. **Qual a função do Bluetooth?** Receber comandos SPP e fornecer informações de estado.

33. **O que são setup e loop?** setup inicializa uma vez; loop executa repetidamente.

34. **Compilar prova funcionamento físico?** Não; sensores, níveis elétricos e temporização real exigem testes de bancada.

35. **O que muda se o carro não refletir eco?** A leitura será indisponível e o US pode não indicar sua presença.

