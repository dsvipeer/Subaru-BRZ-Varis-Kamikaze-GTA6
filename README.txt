SUBARU BRZ VARIS KAMIKAZE - add-on car for GTA VI
by zVipeer
Version 1.1

(Portugues mais abaixo)

==================================================
ENGLISH
==================================================
A new car of its own. It does not replace any car of the game.

FEATURES
- Black by default and takes the game's paint colours; the lettering and carbon parts stay
- Full interior with working dials
- Working headlights, tail lights, brake lights, turn signals and white reversing lights
- Detailed engine under the hood
- Hood, trunk and doors open, wipers and windows work
- Crash damage
- Optional engine sound for this car, no menu

YOU NEED
- GTA VI build 1.0.2.1
- The VODKA or LarpMoreBetter launcher
- s21carloader 1.3 or newer: https://github.com/Parricidium/s21carloader/releases
- Any mod menu with a vehicle spawner that supports add-on vehicles
Single player / offline only.
Made and tested on VODKA. Other setups have different mods and may behave differently.

INSTALL
1. Close the game.
2. Install s21carloader if you do not have it yet.
3. Copy the "mods" folder of this download into your launcher's folder and let it merge
   and replace files when asked. It must look like this:
      <launcher>\mods\0-zvipeer-cars.dll
      <launcher>\mods\s21carloader.dll
      <launcher>\mods\s21carloader\s21build.exe
      <launcher>\mods\subbrz.dll
      <launcher>\mods\subbrz\s21car.json   (and the other files)
4. In the launcher's Mods tab, check that 0-zvipeer-cars, s21carloader and subbrz are on.
5. Start the game through the launcher. The first start takes a little longer.
0-zvipeer-cars.dll finds your game folder and gets the cars that are on ready. All my cars
share this one file.

UPDATING
Close the game and copy the "mods" folder over the old one. Replace the files when asked.

SPAWN
Vehicle code:  0x9FC2C5E0D3DAD54B
Name:          subbrz

WITH MY OTHER CARS
This download holds only this car, and it works together with my other cars. Copy their
"mods" folders in any order. s21carloader has limited room: when not all cars that are on
fit, the ones that fit are loaded and mods\zvipeer-cars.log names the rest. My Gol G4
(golg4) and the Golf (tokyodr) of my Fast and Furious Pack do not fit together.

OPTIONAL: ENGINE SOUND  [BETA]
Copy brz_sound.dll and brz_sound.ini from "optional-engine-sound" into the "mods" folder.
It is for this car only. The volume is in brz_sound.ini, from 0 to 100.
Without it the car has the game's own engine sound.

OPTIONAL: SPAWN MENU (only if your mod menu does not list the car)  [BETA]
The folder "optional-spawner" has a small menu that spawns this car.
It needs VISE with its Luau plugin (0.7.1 or newer): https://github.com/letilav0/VISE
1. Copy the "scripts" folder from optional-spawner into your launcher's folder (next to
   vise.ini) and let it merge.
2. Open the menu in one of two ways:
      - press the APOSTROPHE key  '
      - or open the "BRZ" app on the in-game phone (no key needed)
3. Choose Spawn. The car appears in front of you. Stand in an open place.

CHANGE THE KEY
Everyone has different mods, so that key may already be taken or blocked in your game.
Open scripts\lib\subbrz_config.luau in Notepad, change MENU_KEY and save. The file lists
every key you can use, with its name and code. You can also turn the key or the phone
app off there. The app needs a free spot on the phone; if it does not show, use the key.

REMOVE
If you own the car or parked it in a garage, sell it and save first. Otherwise that save
can stop on a black screen. If it happens, put the car back.
Then delete mods\subbrz.dll and the folder mods\subbrz.
If you have no other car of mine: delete mods\0-zvipeer-cars.dll too.
Engine sound: delete mods\brz_sound.dll and mods\brz_sound.ini.
Spawn menu: delete scripts\subbrz_spawner.luau, and subbrz_config.luau and subbrz_icon.png
in scripts\lib.

IT DOES NOT SHOW UP?
- Open mods\zvipeer-cars.log. It says in plain words which cars are loaded, which are not,
  and why.
- The game's folder was not found: create mods\s21carloader\s21carloader.ini with one line:
      game=D:\path\to\your\game
- The dials stay still: another mod replaces the game's data.rpf, where the list of live
  dials is. Turn that mod off to have them.

RE-UPLOADING
Please do not re-upload this mod to other websites, in full or in part, and do not sell
it or put it behind paid links. Share the link to the original page instead:
https://github.com/dsvipeer/Subaru-BRZ-Varis-Kamikaze-GTA6
Videos and screenshots are welcome.
The GTA VI conversion, texts, pictures and spawn menu are by zVipeer. The original 3D
models belong to their authors.
The optional engine sound is free software under the GPL-3.0 (see its folder); this
notice is not about it.

CREDITS
Subaru BRZ tS Varis Kamikaze for Assetto Corsa by Daiki Naruse
(car model from CSR Racing 2, converted by GM25; tow hook by Sanguine3DX)
Engine sound: built on motorsport_mod by voidlab5 (GPL-3.0)


==================================================
PORTUGUES
==================================================
Um carro novo (add-on). Nao substitui nenhum carro do jogo.

RECURSOS
- Preto por padrao e usa as cores de pintura do jogo; as letras e o carbono ficam
- Interior completo com painel funcionando
- Farois, lanternas, luz de freio, setas e luz de re branca funcionando
- Motor detalhado debaixo do capo
- Capo, porta-malas e portas abrem, limpadores e vidros funcionam
- Danos de batida
- Som de motor opcional so para este carro, sem menu

VOCE PRECISA DE
- GTA VI versao 1.0.2.1
- Launcher VODKA ou LarpMoreBetter
- s21carloader 1.3 ou mais novo: https://github.com/Parricidium/s21carloader/releases
- Qualquer mod menu com spawner de veiculos que suporte carros add-on
Somente um jogador / offline.
Feito e testado no VODKA. Outras instalacoes tem mods diferentes e podem se comportar
de outro jeito.

INSTALACAO
1. Feche o jogo.
2. Instale o s21carloader, se ainda nao tiver.
3. Copie a pasta "mods" deste download para a pasta do seu launcher e aceite mesclar
   e substituir os arquivos. Deve ficar assim:
      <launcher>\mods\0-zvipeer-cars.dll
      <launcher>\mods\s21carloader.dll
      <launcher>\mods\s21carloader\s21build.exe
      <launcher>\mods\subbrz.dll
      <launcher>\mods\subbrz\s21car.json   (e os outros arquivos)
4. Na aba Mods do launcher, confira se 0-zvipeer-cars, s21carloader e subbrz estao ligados.
5. Abra o jogo pelo launcher. A primeira vez demora um pouco mais.
O 0-zvipeer-cars.dll acha a pasta do jogo e prepara os carros que estao ligados. Todos os
meus carros usam este mesmo arquivo.

ATUALIZAR
Feche o jogo e copie a pasta "mods" por cima da antiga. Substitua os arquivos.

COMO CRIAR O CARRO
Codigo do veiculo:  0x9FC2C5E0D3DAD54B
Nome:               subbrz

COM OS MEUS OUTROS CARROS
Este download tem so este carro, e funciona junto com os meus outros carros. Copie as
pastas "mods" em qualquer ordem. O s21carloader tem espaco limitado: quando nem todos os
carros ligados cabem, os que cabem sao carregados e mods\zvipeer-cars.log diz quais ficaram
de fora. O meu Gol G4 (golg4) e o Golf (tokyodr) do meu Fast and Furious Pack nao cabem
juntos.

OPCIONAL: SOM DO MOTOR  [BETA]
Copie brz_sound.dll e brz_sound.ini de "optional-engine-sound" para a pasta "mods".
E so para este carro. O volume fica em brz_sound.ini, de 0 a 100.
Sem isso o carro usa o som de motor do proprio jogo.

OPCIONAL: MENU PARA CRIAR O CARRO (so se o seu mod menu nao mostrar o carro)  [BETA]
A pasta "optional-spawner" tem um menu pequeno que cria este carro.
Precisa do VISE com o plugin Luau (0.7.1 ou mais novo): https://github.com/letilav0/VISE
1. Copie a pasta "scripts" de dentro de optional-spawner para a pasta do seu launcher
   (ao lado do vise.ini) e aceite mesclar.
2. Abra o menu de um destes jeitos:
      - aperte a tecla APOSTROFO  '  (no teclado brasileiro, a tecla do til ~)
      - ou abra o app "BRZ" no celular do jogo (sem tecla)
3. Escolha Spawn. O carro aparece na sua frente. Fique em um lugar aberto.

TROCAR A TECLA
Cada um tem mods diferentes, entao essa tecla pode estar ocupada ou bloqueada no seu jogo.
Abra scripts\lib\subbrz_config.luau no Bloco de Notas, mude MENU_KEY e salve. O arquivo
lista todas as teclas que voce pode usar, com nome e codigo. La voce tambem pode desligar
a tecla ou o app do celular. O app precisa de um espaco livre no celular; se ele nao
aparecer, use a tecla.

REMOVER
Se voce tem o carro ou guardou em uma garagem, venda e salve antes. Senao esse save pode
parar em uma tela preta. Se acontecer, coloque o carro de volta.
Depois apague mods\subbrz.dll e a pasta mods\subbrz.
Se nao tem outro carro meu: apague tambem mods\0-zvipeer-cars.dll.
Som do motor: apague mods\brz_sound.dll e mods\brz_sound.ini.
Menu: apague scripts\subbrz_spawner.luau, e subbrz_config.luau e subbrz_icon.png em
scripts\lib.

O CARRO NAO APARECE?
- Abra mods\zvipeer-cars.log. Ele diz, em ingles simples, quais carros foram carregados,
  quais nao, e por que.
- A pasta do jogo nao foi achada: crie mods\s21carloader\s21carloader.ini com uma linha:
      game=D:\caminho\do\seu\jogo
- Os ponteiros do painel nao mexem: outro mod substitui o data.rpf do jogo, onde fica a
  lista dos paineis. Desligue esse mod para eles funcionarem.

REPOSTAGEM
Por favor, nao reposte este mod em outros sites, inteiro ou em partes, e nao venda nem
coloque atras de links pagos. Compartilhe o link da pagina original:
https://github.com/dsvipeer/Subaru-BRZ-Varis-Kamikaze-GTA6
Videos e capturas de tela sao bem-vindos.
A conversao para GTA VI, os textos, as imagens e o menu de spawn sao de zVipeer. Os
modelos 3D originais pertencem aos seus autores.
O som de motor opcional e software livre sob a GPL-3.0 (veja a pasta dele); este aviso
nao vale para ele.

CREDITOS
Subaru BRZ tS Varis Kamikaze para Assetto Corsa, de Daiki Naruse
(modelo do carro de CSR Racing 2, convertido por GM25; gancho de reboque de Sanguine3DX)
Som do motor: baseado no motorsport_mod, de voidlab5 (GPL-3.0)
