# Compilar e gravar na ESP32 DevKit V1

O firmware completo ocupa aproximadamente 1,8 MB. O erro `Sketch uses ... 137%` com máximo de `1310720 bytes` indica que a partição padrão de aplicativo (cerca de 1,25 MB) foi selecionada. A memória RAM indicada na linha seguinte não é a causa.

No Arduino IDE, abra `Firmware.ino` nesta pasta. O código principal está na aba `Semaforo_Inteligente_ESP32_Firmware.ino` e a página servida pela placa está em `PainelWeb.h`. Selecione:

1. **Ferramentas → Placa → ESP32 Arduino → ESP32 Dev Module** (ou DOIT ESP32 DEVKIT V1, se o menu dessa placa mostrar as mesmas opções).
2. **Ferramentas → Flash Size → 4MB (32Mb)**, somente se a flash física do módulo for de 4 MB.
3. **Ferramentas → Partition Scheme → Huge APP (3MB No OTA/1MB SPIFFS)**.
4. Compile novamente. O máximo exibido deve passar a **3145728 bytes**; com 1804256 bytes, o sketch ocuparia cerca de **57%** dessa partição.
5. Selecione a porta COM correta e grave pelo USB. Com Huge APP, atualização OTA não estará disponível; futuras gravações são pelo USB.

A inscrição `ISM 2.4G 802.11 b/g/n` descreve a faixa de rádio e o padrão Wi-Fi; não informa a capacidade da memória flash. Confira o modelo exato do módulo ou a detecção de flash durante a gravação antes de escolher uma capacidade diferente de 4 MB. Nunca escolha `8MB` apenas para fazer a compilação caber se o módulo tiver 4 MB físicos.

Na revisão 2.3d, C3 fica sem montagem. O sketch agora filtra o botão SW1 por software; mantenha o resistor R18 de 10 kΩ montado.

Para usar o painel após a gravação, conecte o computador ou celular ao Wi-Fi `Semaforo-ESP32-UFU` (senha `12345678`) e abra `http://192.168.4.1` no navegador. Digite `http://` explicitamente. O arquivo `Painel_Semaforo.html` é o código fonte da página; o navegador deve carregá-la a partir da ESP32 para os comandos funcionarem.
