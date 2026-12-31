import re
g=open('docs/guide/index.html').read(); css=g[g.index('<style>'):g.index('</style>')+8]
def box(k,t): return '<div class="box %s"><b class="label">%s</b>%s</div>'%(k,dict(tip='TIP',rem='REMEMBER',warn='WARNING',tech='TECHNICAL STUFF')[k] if k!='try' else 'TRY IT',t)
def fig(n,alt,cap): return '<figure><img src="images/%s.png" alt="%s"><figcaption>%s</figcaption></figure>'%(n,alt,cap)
def table(h,rows): return '<table>\n<tr>'+''.join('<th>%s</th>'%x for x in h)+'</tr>\n'+'\n'.join('<tr>'+''.join('<td>%s</td>'%c for c in r)+'</tr>' for r in rows)+'\n</table>'
def steps(*s): return '<ol class="steps">\n'+'\n'.join('<li>%s</li>'%x for x in s)+'\n</ol>'
def ul(*s): return '<ul>\n'+'\n'.join('<li>%s</li>'%x for x in s)+'\n</ul>'
def p(*s): return '\n'.join('<p>%s</p>'%x for x in s)
def h(t): return '<h4>%s</h4>'%t
C=lambda n:'<a href="#ch%d">Chapter %d</a>'%(n,n)
parts=[]
def part(i,t,sub,chs): parts.append((i,t,sub,chs))
n=[0]
def ch(t,*body): n[0]+=1; return (n[0],t,'\n\n'.join(body))

part('part1','Part I: Getting Started','What QEMU does, installing it, and its Choices window',[
ch('What QEMU does',
 p('QEMU is a computer made of software: a PC, or a Power Mac. It has a processor, memory, discs, a graphics card, a sound card and a network card, all pretend, and it shows its screen in a window on the RISC OS desktop. You put a disc image in it, switch it on, and whatever is on the disc starts up as it would on a real one of the 1990s.',
   'This guide calls that pretend PC or Mac <b>a computer</b>, as QEMU\'s own windows do. You can set up as many as you like, each with its own settings and discs.'),
 h('What you can do with it'),
 ul('<b>Run Windows 95</b> and its programs in a window or on the full screen.','<b>Run Mac OS 9</b> on a Power Mac with a G3 or G4 processor (%s).'%C(12),'<b>Play games</b> of that time, including Direct3D games on a PC and OpenGL games on a Mac.','<b>Hear them:</b> both kinds of computer have a sound card.','<b>Go online:</b> the computer shares your machine\'s network connection.','<b>Keep working:</b> with MWC, the computer runs on your machine\'s other processor cores and leaves the desktop\'s core free.'),
 h('What you need'),
 table(['You need','Because'],[
  ['RISC OS 5 on a Raspberry Pi 4 or an ARMX6','They are the machines it has been tried on. The Pi 4 is much the faster (%s).'%C(16)],
  ['!SharedLibs and !MesaLibs 20.3.5-36 or later','They draw the window. Get them from PackMan.'],
  ['About 100 MB of free memory','For a PC with 64 MB, which suits Windows 95. A Mac needs about 350 MB.'],
  ['Your own copy of Windows, Mac OS or another system','None is supplied.'],
  ['!RISC3D (recommended)','It draws the picture, and 3D games, with your machine\'s graphics processor.'],
  ['MWC 1.18 or later (recommended)','It lets the computer use the other processor cores. Without it, everything shares one.'],
  ['SharedSound, StreamManager and SharedSoundBuffer in !System','For sound. Without them the computer runs silently. Without MWC the sound breaks up.'],
  ['A web browser, such as NetSurf or Iris','Only for reading this guide from QEMU\'s menu.']]),
 box('tech','QEMU is a well-known open-source emulator that runs on most systems. This is version 10.2.0, the last to support 32-bit ARM computers like ours. It translates the computer\'s instructions into ARM ones as it goes and keeps the translations, so a loop is only translated once. A 32-bit machine can\'t run 64-bit systems in QEMU, so those are out.')),
ch('Installing and starting',
 h('Installing'),
 steps('Unzip <code>QEMU-10.2.0-riscos1-beta5.zip</code> with SparkFS or another program that keeps RISC OS file types.','Drag <b>!QEMU</b> to wherever you keep your applications. If you have an older one, quit it first and replace it: your computers, their settings and their discs are kept.','Install !SharedLibs and !MesaLibs with PackMan, if you haven\'t got them. Install !RISC3D and MWC too if you can: each has its own instructions.'),
 h('Starting'),
 p('Double-click <b>!QEMU</b>. Its icon goes on the icon bar and the <b>Choices</b> window opens. That\'s where you set up and start your computers.'),
 fig('choices','The Choices window','The Choices window, with a computer called AgeOfEmpires.'),
 h('The icon bar icon'),
 p('Click <b>Select</b> on the icon to open the Choices window. Click <b>Menu</b> for this menu:'),
 fig('start-menu','The icon bar menu and its Start submenu','The icon bar menu. Start lists your computers.'),
 table(['Item','What it does'],[
  ['Info','Move to the arrow to see the program\'s version, author and licence.'],
  ['Help...','Opens QEMU\'s short <code>!Help</code> file.'],
  ['User guide','Opens this guide in your web browser. If no browser has been seen yet, QEMU says so.'],
  ['Start','Lists your computers. Choose one to switch it on.'],
  ['Choices...','Opens the Choices window.'],
  ['Quit','Closes Choices and removes the icon.']]),
 box('rem','This icon goes away while a computer is on, and comes back when the last one is off. Each computer that\'s on has an icon of its own, and <b>Choices...</b> on its menu opens the same window.'),
 fig('info-box','The About this program box','Info: check the version here before reporting a problem.')),
ch('Finding your way round Choices',
 p('The window shows one computer at a time. Click the arrow button beside its name to choose another.'),
 fig('computers','The list of computers','Choosing another computer.'),
 table(['Button','What it does'],[
  ['New','A new computer with the usual settings.'],
  ['Copy','A new computer with the same settings as this one. It uses the same discs until you change them.'],
  ['Delete','Forgets this computer, after asking. Its discs are kept.'],
  ['Save','Keeps the settings and closes the window.'],
  ['Start','Keeps the settings and switches the computer on.'],
  ['Cancel','Forgets your changes and closes the window.']]),
 box('tip','Click Save, Start or Cancel with <b>Adjust</b> to leave the window open.'),
 h('The settings'),
 table(['Setting','What it means'],[
  ['Processor','What the computer believes it has: a 486, Pentium, Pentium II or Pentium III for a PC, or a PowerPC G3 or G4 for a Mac (%s). It hardly changes the speed. Pentium suits Windows 95.'%C(12)],
  ['Memory','64 MB is plenty for Windows 95. It comes out of your machine\'s free memory while the computer is on.'],
  ['Start from','Hard disc, CD or floppy: which one is tried first.'],
  ['Card','Cirrus Logic 5446 (PCs only), which Windows 95 has a driver for; Standard VGA; or RISC3D GFX, for 3D games on a PC (%s) or a Mac (%s).'%(C(11),C(12))],
  ['Size, Full screen','How large the screen is shown (%s).'%C(7)],
  ['3dfx Voodoo card','PCs only. A second graphics card, for 3D games only (%s). Not needed with RISC3D GFX.'%C(11)],
  ['Draw 3D with the GPU','Lets your machine\'s graphics processor draw for the 3dfx card. Leave it on.'],
  ['Sound card, Queue','The sound card, and how much sound is kept ready (%s).'%C(9)],
  ['Network card','The network card (%s).'%C(10)],
  ['Hard disc, Second, CD, Floppy','The disc images in its drives. Drag files to these boxes. A Mac has no floppy drive.'],
  ['Use the other processor cores','Uses MWC. Untick it to run everything on one core.'],
  ['Fast floating point','PCs only. Uses your machine\'s own floating point for the computer\'s. Untick it only if a program\'s sums come out wrong.'],
  ['Options','QEMU\'s own command line options, for experts (%s). File names in it are in Unix form.'%C(18)]]),
 box('rem','Changes to a computer that is on take effect the next time you start it.'),
 box('tip','Run <b>!Help</b> and point at anything in the window to see what it does.'))])

part('part2','Part II: Your First Computer','From an empty disc to a running system',[
ch('Discs and disc images',
 p('A computer\'s disc is a file on your own disc, called a <b>disc image</b>. The computer sees a whole hard disc, CD or floppy; you see one file, which you can copy, back up or delete.'),
 table(['Kind','What it is'],[
  ['qcow2','QEMU\'s own hard disc image. It only takes up as much room as has been used, so a 500 MB disc starts at well under 1 MB. The kind to choose.'],
  ['Raw','A hard disc copied byte for byte. It takes its whole size on your disc.'],
  ['ISO','A copy of a CD.'],
  ['Floppy image','A copy of a floppy disc, for example 1,474,560 bytes for a 1.44 MB one.']]),
 h('Making an empty hard disc'),
 steps('In Choices, click <b>New</b> and type a name for the computer.','Click <b>New disc...</b>','Type a size. 500 MB suits Windows 95, and 2000 MB Mac OS 9.','Drag the file icon to a directory display. The disc is made there, and goes into the computer\'s <b>Hard disc</b> box, or <b>Second</b> if that\'s in use.'),
 fig('new-disc','The New disc window','Making a 500 MB disc.'),
 box('rem','The new disc is empty, like one fresh from the shop. Windows or DOS has to partition and format it before it can be used. Their set-up discs do that.')),
ch('Installing a system',
 p('Installing works as on a real PC: put the set-up discs in, start from one, and answer its questions. This chapter goes through Windows 95, step by step; %s does the same for Mac OS 9.'%C(12)+' Most of the pictures are of a real installation on a Raspberry Pi 4, which took about 45 minutes, and ten more for step 5.'),
 h('What you need'),
 ul('<b>A Windows 95 CD image</b> (an ISO), and its product key.','<b>A start-up floppy image,</b> as most Windows 95 CDs can\'t start a PC by themselves. <code>FreeDOS-floppy.zip</code>, on the same page as QEMU, has one that\'s free and ready to use.','<b>About 300 MB</b> free on your disc, besides the CD image.'),
 h('1. Set up the computer'),
 steps('In Choices, click <b>New</b> and type a name.','Click <b>New disc...</b>, leave the size at 500 MB, and drag the icon to a directory display. It goes into the <b>Hard disc</b> box by itself.','Drag the CD image to the <b>CD</b> box, and the floppy image to the <b>Floppy</b> box.','Set <b>Start from</b> to Floppy, and click <b>Start</b>.'),
 fig('install-drag','Dragging the CD image to the CD box','Dragging the CD image to its box.'),
 fig('install-choices','The Choices window, ready to start','Ready to start.'),
 h('2. Prepare the hard disc'),
 fig('install-floppy','The FreeDOS floppy\'s first screen','The floppy tells you what to type.'),
 steps('Type <code>FDISK /AUTO</code> and press Return.','Press Menu, choose <b>Reset...</b>, then <b>Reset</b>. The computer starts from the floppy again.','Type <code>FORMAT C: /S</code> and press Return. Type <code>YES</code>. Press Return again when it asks for a label.'),
 h('3. Run Setup'),
 p('Type <code>WIN95</code> and press Return (for Windows 98, <code>WIN98</code>). Then follow the instructions. Most questions only need <b>Next</b>, but:'),
 ul('<b>Analyzing Your Computer:</b> tick the CD-ROM drive, network adapter and sound card. The bar can stop for half a minute at a time.','<b>Startup Disk:</b> choose <b>No</b>. Making one failed when it was tried, and it would wipe the floppy image. Windows 98 doesn\'t ask first: click <b>Cancel</b> at <b>Insert Disk</b>, then <b>OK</b>.'),
 fig('install-setup','Setup looking at the hardware','Setup looks at the computer\'s hardware.'),
 fig('install-copying','Setup copying files','Copying the files takes about six minutes.'),
 p('When it says <b>Finishing Setup</b>, press Menu and choose <b>Floppy</b>, then <b>Eject</b>. Then click <b>Finish</b>. If Setup says there\'s still a floppy in the drive, just click <b>OK</b>.'),
 fig('install-eject','The Floppy menu, with Eject','Floppy, then Eject: take it out before the computer restarts.'),
 h('4. Windows starts'),
 p('Windows sets itself up, asks for your time zone and offers to add a printer (choose <b>Cancel</b>). It restarts by itself once or twice. Some versions then install Internet Explorer.'),
 fig('install-desktop','The new Windows 95 desktop','The first desktop, with Setup still to finish.'),
 p('Shut Windows down, and set <b>Start from</b> to Hard disc in Choices. You can clear the Floppy box, but leave the CD in: Windows will want it for the next step.'),
 h('5. Let Windows find the rest'),
 p('Windows 95\'s Setup misses the part of the computer that the network and graphics cards are on. Until you tell it, there\'s no network, and there are few colours and screen sizes. You only do this once:'),
 steps('Open <b>Control Panel</b>, then <b>System</b>, then <b>Device Manager</b>.','Under <b>System devices</b>, choose <b>Plug and Play BIOS</b> (it has a yellow mark) and click <b>Properties</b>.','On the <b>Driver</b> page, click <b>Update Driver...</b>, choose <b>No, select driver from list</b>, and click Next.','Choose <b>Show all hardware</b>, then <b>PCI bus</b>, and click <b>Finish</b>. Restart when it asks.'),
 fig('install-pci-bus','Choosing PCI bus from the list','PCI bus is at the end of the list.'),
 p('Windows then finds the new hardware:'),
 ul('<b>PCI Bridge:</b> click Next, then Finish. It has no driver, and doesn\'t need one.','<b>The network card:</b> give the computer a name and a workgroup, such as WORKGROUP.','<b>Version Conflict:</b> always answer <b>Yes</b>, to keep the newer file.'),
 p('Restart once more. For the internet, add TCP/IP as in %s.'%C(10)),
 fig('install-online','Internet Explorer showing a web page','The new computer on the internet.'),
 box('tip','When it all works, shut Windows down and copy the hard disc image. If anything goes wrong later, you won\'t have to do this again.'),
 box('warn','Windows 95 has been installed this way once, with OSR 2.5 and FreeDOS. Other versions of Windows 95 haven\'t been tried. Windows 98 Second Edition has been installed the same way too, on QEMU on a PC with the same changes, and its sound, network card and RISC3D GFX card work there; the last part of its Setup has been run on a Raspberry Pi 4 as well. If you try one, please say how it went.'),
 h('Other systems'),
 p('Set <b>Start from</b> to CD if the CD can start a PC, or Floppy if it needs a floppy. When it has finished, set it back to Hard disc. A Windows 98 CD that can start a PC shows a menu for ten seconds: press <code>2</code>, then Return. If you don\'t, it tries the hard disc, and an empty one leaves a blank screen. Setup from that menu doesn\'t set Windows up for PCI cards, though, so the FreeDOS floppy is better for Windows 98.','<b>If Windows 98 is installed already and hasn\'t found the network card:</b> open <b>Control Panel</b>, <b>System</b>, <b>Device Manager</b>, <b>System devices</b> and <b>Plug and Play BIOS</b>. Choose <b>Driver</b>, <b>Update Driver</b>, then to display a list, <b>Show all hardware</b> and <b>PCI bus</b>. After a restart Windows finds the cards one after another.','The FreeDOS floppy is useful by itself too. For DOS programs that use a mouse, type <code>CTMOUSE</code> first.'),
 h('Already have a disc image?'),
 p('If you have a hard disc image from another emulator, drag it to the <b>Hard disc</b> box and click Start. It has to be a raw or qcow2 image: convert others first, for example with <code>qemu-img</code> on another computer. Use a copy: Windows will find new hardware the first time, and changes its settings to suit.'),
 h('Windows 95 on a fast processor'),
 p('Windows 95 normally stops with "Windows protection error" on a fast processor. QEMU gets round that, so you don\'t need Microsoft\'s or anyone else\'s patch.')),
ch('Using the computer',
 p('Click <b>Start</b> and the computer\'s window opens. Each computer that is on has an icon of its own on the icon bar, with its name under it and a badge in the corner: x86 for a PC, or PPC for a Mac.'),
 fig('icons','Two icons on the icon bar','A PC and a Mac on the icon bar.'),
 fig('windows95','Windows 95 in a window','Windows 95. The title bar says how to get the pointer back.'),
 h('The pointer'),
 p('Click <b>Select</b> in the window to give the computer the pointer. RISC OS\'s pointer disappears and the computer\'s own moves instead. Press <b>Menu</b> to get it back.','While the computer has the pointer, <b>Select</b> is its left mouse button and <b>Adjust</b> its right one.'),
 h('The keyboard'),
 p('The keyboard goes to the computer while its window has the input focus: click in the window if it hasn\'t. Every key goes to it but one, <kbd>Shift</kbd>+<kbd>F11</kbd>, which switches to full screen and back.'),
 h('The menu'),
 fig('window-menu','The window\'s menu','The menu over the computer\'s window.'),
 table(['Item','What it does'],[
  ['Full screen','Fills the screen, or goes back to a window.'],
  ['Size','How large the screen is shown in the window.'],
  ['CD, Floppy','<b>Eject</b> takes it out. Below that are the last eight images that were in the drive: click one to put it in.'],
  ['Send Ctrl-Alt-Delete','Presses those keys on the computer. For PCs.'],
  ['Pause','Stops the computer until you choose it again. Its clock stops too.'],
  ['Press power button','Presses its power button. Later systems shut themselves down; Windows 95 takes no notice, and nor does a Mac.'],
  ['Reset...','Restarts it, like the reset button on the front of a PC.'],
  ['Switch off...','Switches it off, as if at the wall.']]),
 h('Closing the window'),
 p('If you click the window\'s close icon while the computer is on, QEMU asks what you want:'),
 fig('close-window','The question asked when you close the window','Closing the window of a computer that\'s on.'),
 ul('<b>Hide window</b> leaves the computer running. Click its icon to see it again.','<b>Switch off</b> switches it off as if at the wall: see the warning below.','<b>Cancel</b>, or <kbd>Return</kbd> or <kbd>Escape</kbd>, changes nothing.'),
 p('The icon has a menu too, with Choices... and Quit.'),
 fig('pc-icon-menu','The running computer\'s icon bar menu','A running computer\'s icon and its menu.'),
 h('Switching off'),
 p('Shut the computer down from inside first. In Windows 95, choose <b>Start</b>, then <b>Shut Down</b>, then <b>OK</b>. In Mac OS 9, choose <b>Special</b>, then <b>Shut Down</b>. QEMU closes by itself when the system has finished.','MS-DOS has nothing to shut down: leave any program you\'re in, then choose <b>Switch off...</b>.'),
 fig('switch-off','The question asked before switching off','What you see if you choose Switch off... or Quit.'),
 box('warn','Switching off without shutting down can lose work, as on a real PC. Windows then runs ScanDisk or offers Safe mode the next time. Shut your computers down before you switch your own machine off, too.'),
 box('try','Start your computer, give it the pointer, and get it back with Menu. Press <kbd>Shift</kbd>+<kbd>F11</kbd> twice. Close the window, choose <b>Hide window</b>, then click the icon to bring it back.')),
ch('Size and full screen',
 p('<b>To fit</b> chooses the largest of 100%, 150% and 200% that fits on your screen. You can also choose one of them yourself. Change it from the menu at any time, or set it in Choices.'),
 fig('size-menu','The Size menu','Choosing a size.'),
 p('<kbd>Shift</kbd>+<kbd>F11</kbd> fills the screen, with black at the sides if the shapes differ. Your screen mode isn\'t changed. Tick <b>Full screen</b> in Choices to have the computer start that way.'),
 fig('full-screen','Windows 95 on the full screen','Windows 95 on the full screen.'),
 box('tip','In full screen, press <b>Menu</b> to get the pointer and the menu, just as in a window.'))])

part('part3','Part III: Doing More','CDs, sound, the network and games',[
ch('CDs and floppies',
 p('While a computer is on, drop an ISO or a floppy image on its window or its icon to put it in the drive. After that it\'s in the menu too, under <b>CD</b> or <b>Floppy</b>, with <b>Eject</b> to take it out. A PC notices as if you\'d changed a real disc.','A CD image needs a name that ends in <code>/iso</code>, or the file type &amp;DF6. If QEMU asks for a CD or floppy image when you drop one, rename it.',
   'You can also set them in Choices, so that they\'re in the drives when it starts.'),
 box('rem','Hard discs can\'t be changed while the computer is on. Set them in Choices.'),
 p('A Mac is different. Drag the disc\'s icon to the Trash inside the Mac before you change it. It has no floppy drive, so a floppy\'s image goes in its CD drive (%s).'%C(12)),
 h('Getting files into the computer'),
 ul('<b>On a CD:</b> put the files in an ISO image and drop it on the window. This is the simplest way.','<b>Over the network:</b> download them with the computer\'s own web browser (%s).'%C(10),'<b>On a floppy image,</b> for something small.')),
ch('Sound',
 p('A PC has a Sound Blaster 16, which Windows 95 and most DOS games know, and a Mac has its own sound chip. Its sound goes through SharedSoundBuffer, so it mixes with other programs\'.',
   'DOS games may ask for its settings: address 220, IRQ 5, DMA 1, high DMA 5.'),
 h('If the sound breaks up'),
 p('Raise <b>Queue</b> in Choices from 120 to 200. More sound is then kept ready, and it is heard that much later.'),
 box('rem','It plays sound but can\'t record it.')),
ch('The network',
 p('A PC has an AMD PCnet network card, which Windows 95 has a driver for. It shares your machine\'s connection: the computer can reach the internet and your own network, but nothing can reach it from outside. A Mac has a network card too, and Mac OS 9 needs no setting up for it.'),
 fig('internet','Internet Explorer 4 in Windows 95','Internet Explorer 4 showing a web page.'),
 fig('mac-internet','Internet Explorer 5 in Mac OS 9','The same on a Mac: Internet Explorer 5 in Mac OS 9.'),
 h('Setting up Windows 95'),
 steps('Open <b>Control Panel</b>, then <b>Network</b>.','If there\'s no AMD PCNET card in the list, see step 5 in %s first.'%C(5),'Click <b>Add</b>, <b>Protocol</b>, <b>Microsoft</b>, then <b>TCP/IP</b>. It gets its address by itself.','Set <b>Primary Network Logon</b> to <b>Windows Logon</b>, so that Windows asks for a name once and not every time.','Click OK, and restart Windows when it asks.','The first time, Internet Explorer offers to connect you. Choose the last answer, that you already have a connection.'),
 box('rem','Browsers from the 1990s can\'t open most of today\'s web sites, which are secured in ways they don\'t know. <code>http://frogfind.com</code> is made for them.'),
 box('warn','Windows 95 has had no security fixes for a very long time. Don\'t type passwords into it, or use it for anything private.'),
 box('tech','The computer\'s address is 10.0.2.15, and 10.0.2.2 is your own machine. Addresses are given out by QEMU, and connections leave through RISC OS\'s own sockets, so nothing needs setting up. <code>ping</code> may not work beyond your machine.')),
ch('Games and 3D cards',
 p('This chapter is about PCs; for a Mac, see %s.'%C(12),'Most games of the time draw everything with the processor, and need nothing special. Age of Empires and Age of Empires II are like that.'),
 fig('age','Age of Empires in a window','Age of Empires: up to about 65 frames a second on a Raspberry Pi 4.'),
 fig('age2','Age of Empires II in a window','Age of Empires II, at 1024x768.'),
 p('Others can use a 3D card. There are two to choose from, and one is enough:'),
 table(['','RISC3D GFX','3dfx Voodoo'],[
  ['For','Direct3D games, up to DirectX 7','Direct3D games. It should do for those made for 3dfx (Glide) too, but none has been tried'],
  ['Its driver','Supplied, for Windows 95','3dfx\'s own, which isn\'t supplied'],
  ['The desktop','It draws that too, in up to 16 million colours','The ordinary card still draws it'],
  ['Speed','The faster one','Slower: the computer\'s processor does more of the work']]),
 h('RISC3D GFX'),
 fig('choices-card','The Card menu in Choices','Choosing the card.'),
 p('This card isn\'t a copy of a real one. Its driver hands a game\'s triangles straight to QEMU, which draws them with your machine\'s graphics processor.'),
 steps('Shut the computer down. In Choices, set <b>Card</b> to <b>RISC3D GFX</b> and start it again.','Windows finds a <b>Standard PCI Graphics Adapter</b>. Press <b>Next</b>: the driver\'s disc is already in the floppy drive, unless you\'ve put another there or Start from is set to Floppy.','When it has found <b>RISC3D GFX</b>, press <b>Finish</b>. If it asks for the disc, press <b>OK</b>, type <code>a:\\</code> and press <b>OK</b> again.','Say <b>Yes</b> to restarting.','In Windows 95, install DirectX 7 or the version that came with the game. Windows 98 Second Edition has DirectX 6 already, which is enough for games of its time. Then choose Direct3D in the game\'s own settings.'),
 box('tip','If Windows finds nothing, do step 5 in %s first.'%C(5)),
 fig('gfx-found','Windows has found the RISC3D GFX driver','Windows has found the driver.'),
 fig('populous-gfx','Populous drawn by RISC3D GFX','Populous: The Beginning, drawn by RISC3D GFX.'),
 box('rem','A game has to use Direct3D for the card to help it. Choose 65,536 colours or more: 3D doesn\'t work in 256.'),
 box('tech','The driver works in Windows 95, and in Windows 98 Second Edition with its own DirectX 6. Transforming and lighting are left to Direct3D, in the computer. There are no compressed textures, stencils or bump maps.'),
 h('The 3dfx Voodoo card'),
 p('Tick <b>3dfx Voodoo card</b> in Choices to add it. It works beside the ordinary graphics card, as the real ones did: Windows uses the ordinary card, and a game takes over the screen with the 3dfx when it starts.'),
 steps('Shut the computer down, tick <b>3dfx Voodoo card</b> and start it again. Windows finds new hardware.','Give it 3dfx\'s own driver for a Voodoo 1. It isn\'t supplied. Version 3.01.00 works in Windows 95.','Install DirectX if the game needs it. Most come with it.','Choose the 3dfx or Direct3D version in the game\'s own settings.'),
 box('rem','Windows goes on naming the Cirrus Logic card as its display. That\'s right: the 3dfx card only does 3D.'),
 fig('populous','Populous drawn by the processor','Populous: The Beginning, drawn by the computer\'s processor.'),
 fig('populous-3dfx','Populous drawn by the 3dfx card','The same place drawn by the 3dfx card, with smoother textures.'),
 box('tip','A game\'s 3D version looks better, but it isn\'t always faster. On a Raspberry Pi 4, Populous draws about 27 frames a second by the processor, 27 with RISC3D GFX and 20 with the 3dfx card. Try both.')),
ch('A Power Mac',
 p('Choose a PowerPC processor and the computer is a Power Mac, for Mac OS 9. It has been used with Mac OS 9.2.1. Mac OS isn\'t supplied: you need its CD, or an ISO of it.'),
 box('rem','A Mac is hard work for the machine. On a Raspberry Pi 4 it takes about two minutes to start. On the ARMX6 it takes about five, and is too slow to be of much use.'),
 h('1. Set up the Mac'),
 steps('In Choices, click <b>New</b> and type a name.','Set <b>Processor</b> to <b>PowerPC 750CX (G3)</b>. Memory changes to 256 MB, which suits Mac OS 9. Your machine needs about 350 MB free.','Click <b>New disc...</b>. It suggests 2000 MB, which is a good size. Drag the icon to a directory display.','Drag the Mac OS CD image to the <b>CD</b> box.','Set <b>Start from</b> to <b>CD</b>, and click <b>Start</b>.'),
 fig('mac-processor','The Processor menu','Choosing a processor. The PowerPCs make it a Mac.'),
 fig('mac-choices','The Choices window set up for a Power Mac','A Power Mac in Choices. What a Mac doesn\'t have is greyed out.'),
 h('2. Prepare the hard disc'),
 p('Mac OS starts from the CD. The new disc isn\'t on its desktop yet, as it\'s empty.'),
 steps('On the CD, open <b>Utilities</b>, then <b>Drive Setup</b>.','Click the line that says <b>&lt;not initialized&gt;</b>, then <b>Initialize...</b>, then <b>Initialize</b> again.','When it says that it was successful, choose <b>Quit</b> from the File menu. A disc called "untitled" is on the desktop.'),
 fig('mac-drive-setup','Drive Setup with the new disc chosen','Drive Setup. The new disc is the one that isn\'t initialized.'),
 h('3. Install Mac OS'),
 steps('On the CD, open <b>Mac OS Install</b> and follow it. The disc to install on is "untitled".','When it has finished, quit it and choose <b>Special</b>, then <b>Shut Down</b>.','In Choices, set <b>Start from</b> to <b>Hard disc</b>, and start the Mac again. Mac OS asks a few questions the first time.'),
 fig('mac-installer','The Mac OS installer','The installer goes through four steps.'),
 fig('mac-desktop','The Mac OS 9 desktop','Mac OS 9.2.1 on a Raspberry Pi 4.'),
 h('Using it'),
 table(['On a Mac','Here'],[
  ['The Command key','The Windows key'],
  ['Option','Alt'],
  ['The mouse button','Select. Adjust does nothing useful in most programs: hold <b>Ctrl</b> and click Select for a Mac\'s own menus'],
  ['Eject a CD','Drag its icon to the Trash inside the Mac, then choose another from the window\'s menu or drop it on the window. While the Mac is using a disc, QEMU won\'t change it.'],
  ['A floppy','There\'s no floppy drive. Put a floppy\'s image in the CD drive.'],
  ['Switch off','<b>Special</b>, then <b>Shut Down</b>. QEMU closes by itself. <b>Restart</b> works too. If either does nothing, see the tip below.']]),
 box('warn','Always use Shut Down. If you don\'t, Mac OS checks the whole disc the next time it starts.'),
 box('tip','Turn Software Update off: open its control panel and untick <b>Update software automatically</b>. Once a week it asks Apple\'s server, which now sends it to a secure page that Mac OS 9 can\'t open. It then never quits, and Restart and Shut Down do nothing. If that has happened, choose <b>Reset...</b> on QEMU\'s menu.'),
 h('3D games: RISC3D GFX'),
 p('Programs for QuickDraw 3D and OpenGL can be drawn by your machine\'s graphics processor. The two drivers are supplied.'),
 steps('Shut the Mac down. In Choices, set <b>Card</b> to <b>RISC3D GFX</b> and start it again.','A disc called <b>RISC3D GFX</b> is on the Mac\'s desktop. Open it.','Drag <b>RISC3D GFX</b> and <b>RISC3D OpenGL</b> onto the hard disc\'s <b>System Folder</b>, and press <b>OK</b> when it offers to put them in Extensions.','Programs that you start after that use them. <b>GLTest</b>, on the same disc, shows whether they do.'),
 fig('mac-drivers','The RISC3D GFX disc on the Mac\'s desktop','The drivers\' disc.'),
 fig('mac-quake3','Quake III Arena in Mac OS 9','The Quake III Arena demo in Mac OS 9, on a Raspberry Pi 4.'),
 table(['On a Raspberry Pi 4','Frames a second'],[
  ['Quake III Arena demo, its own timed demo, 640x480','about 20'],
  ['Age of Empires II Gold, 800x600','34-38 in the first town']]),
 h('What doesn\'t work yet'),
 ul('Only the G3s and G4s in Choices are offered. Others have been tried, and don\'t start Mac OS.','Mac OS X 10.2 starts on a Raspberry Pi 4, but it\'s slow: about three and a half minutes to the Finder. It isn\'t supported yet.','Glide games, and a few parts of OpenGL.','Age of Empires II\'s opening film is black, with its sound.','Quake III takes nearly two minutes to load a level.','Once in 27 starts the Mac stopped at the yellow screen it shows first. Choose <b>Switch off...</b> and start it again.')),
ch('Several computers',
 p('You can have more than one computer on at a time, if you have the memory. Each is a program of its own, with its own window and icon. To start another, click Menu on the first one\'s icon, choose <b>Choices...</b>, pick the other and click <b>Start</b>.',
   'Two computers can\'t have the same hard disc at once. To have two alike, make a copy of the disc image, use <b>Copy</b> in Choices, and drag the copied image to the new computer\'s <b>Hard disc</b> box.'),
 h('Starting one without Choices'),
 p('Put this in an Obey file, with the name of your computer, and double-click it:','<code>Run &lt;QEMU$Dir&gt;.!Run @Windows95</code>'),
 p('Open the directory !QEMU is in first, so that RISC OS knows where it is. A space or other unusual character in a name becomes <code>_</code>: look in <code>&lt;Choices$Write&gt;.QEMU.Machines</code> for the exact names.'))])

part('part4','Part IV: Looking After Things','Safe discs and good speed',[
ch('Keeping your discs safe',
 ul('<b>Shut the computer down</b> before copying its disc image. A copy made while it\'s on may not work.','<b>Keep a copy</b> of the image once your system is set up. If anything goes wrong, copy it back.','<b>Leave room</b> on your own disc. A qcow2 image grows as the computer uses it, up to its full size.'),
 box('warn','This is a beta. Don\'t keep the only copy of anything that matters on a disc image.'),
 box('tech','Small writes to a disc can wait in memory for up to a second, which makes Windows much quicker to start. They\'re written when the computer is shut down or switched off, or asks for it. If your own machine loses power, that last second can be lost.')),
ch('The clock',
 p('The computer\'s clock is set from yours when it starts. It keeps time by itself after that, but stops while the computer is paused.')),
ch('How fast is it?',
 p('These were measured with MWC 1.24 or later and RISC3D. All but the last two are with Windows 95.'),
 table(['','Raspberry Pi 4','ARMX6'],[
  ['Windows 95 ready to use','about 26 seconds','about a minute'],
  ['Age of Empires, battle, 800x600','48-65 frames a second','5-9'],
  ['Age of Empires II, town, 1024x768','39-47','about 5'],
  ['Populous, village, 640x480','27','4-5'],
  ['The same, with RISC3D GFX','27-28','4'],
  ['The same, with the 3dfx card','20','3'],
  ['Mac OS 9.2.1 ready to use','about 2 minutes','about 5 minutes'],
  ['Quake III Arena demo in Mac OS 9, 640x480','about 20','not tried']]),
 p('So a Pi 4 plays games of about 1997 to 1999 well. The ARMX6 runs Windows and ordinary programs, but is too slow for games like these.'),
 h('Making it faster'),
 ul('Use <b>MWC</b> and <b>RISC3D</b>. MWC doesn\'t make the computer itself much faster, but it keeps it from holding up your desktop, and the other way round.','For a PC, leave <b>Fast floating point</b> ticked.','Choose a smaller screen or fewer details in the game.','Turn off the game\'s music, as working it out takes some of the processor\'s time.'))])

part('part5','Part V: The Part of Tens','Quick answers',[
ch('Problems and what to do about them',
 table(['Problem','What to do'],[
  ['"The hard disc of ... isn\'t there"','The disc image has been moved or renamed. Drag it to its box in Choices again.'],
  ['"The computer couldn\'t be started"','The box gives QEMU\'s reason. If it says that a disc is in use, the computer is probably on already.'],
  ['"QEMU needs !SharedLibs and !MesaLibs"','Install them with PackMan, then open <code>!Boot.Resources</code> once or restart.'],
  ['The pointer has disappeared','The computer has it. Press <b>Menu</b>.'],
  ['The keyboard does nothing','Click in the computer\'s window.'],
  ['"No bootable device"','The disc in <b>Start from</b> is empty or can\'t start a PC. Check the boxes and Start from. A Mac says "No valid state has been set" instead.'],
  ['Windows runs ScanDisk, or offers Safe mode','It wasn\'t shut down last time. Let ScanDisk finish and choose Normal.'],
  ['No sound','Check that <b>Sound card</b> is ticked, that the sound modules are in !System, and the volume in the computer and in RISC OS.'],
  ['The desktop is slow while it runs','Install MWC and tick <b>Use the other processor cores</b>.'],
  ['Windows stops at "Please wait while your computer shuts down"','Seen once. Wait a minute, then choose <b>Switch off...</b>.'],
  ['It doesn\'t answer when you choose Switch off...','Wait five seconds and choose it again. QEMU then offers to end it.']]),
 fig('cant-start','A box saying that a hard disc isn\'t there','This disc image isn\'t where it was.'),
 box('tip','If you report a problem, send the log with it: <code>&lt;Wimp$ScrapDir&gt;.qemulog</code>. A second computer writes <code>qemulog2</code>, and so on. Each start replaces the last one\'s log, so copy it first.')),
ch('Ten things for experienced users',
 '<ol>\n'+'\n'.join('<li>%s</li>'%x for x in [
  '<b>Options:</b> the box takes QEMU\'s own options, as described at <code>www.qemu.org/docs</code>. They\'re added after the ones from the window.',
  '<b>A whole command line:</b> <code>!QEMU -m 64 ...</code> in an Obey file uses only what you give it. File names are in Unix form there: <code>/SDFS::Name.$/PC/disc.qcow2</code>.',
  '<b>Settings</b> are one text file for each computer in <code>&lt;Choices$Write&gt;.QEMU.Machines</code>.',
  '<b>What runs where:</b> the emulated processor, the devices and discs, and the 3D card each have a thread. MWC runs them on the other cores; only the window and the operating system\'s own calls need core 0.',
  '<b>Floating point:</b> sums in single and double precision go straight to the ARM\'s VFP. Anything unusual (infinities, extended precision, odd rounding) is done exactly, in software.',
  '<b>The Windows 95 delay loop:</b> QEMU makes an empty <code>LOOP</code> take 20 billionths of a second a turn at first. <code>QEMU$LoopTime</code> changes that; 0 turns it off.',
  '<b>Disc writes:</b> <code>QEMU$DiscDelay</code> is how long small ones may wait, in thousandths of a second. 1000 if not set, 0 for none.',
  '<b>Turning things off:</b> set <code>QEMU$MWC</code>, <code>QEMU$X87</code>, <code>QEMU$PPCFloat</code> (a Mac\'s floating point) or <code>QEMU$NEON</code> to 0. They apply to computers started afterwards.',
  '<b>Two programs:</b> <code>qemu-i386</code> is the PC and <code>qemu-ppc</code> the Mac. <code>!QEMU</code> runs the second if the options have <code>-M mac99</code>. QEMU can be built for other computers, but they aren\'t in here.',
  '<b>Source:</b> all of it is published beside the program, under the GNU General Public Licence, version 2. <code>!QEMU.Licences</code> has the rest.'])+'\n</ol>')])

appendix='''<h2 class="part" id="appA">Appendix: keys, mouse and menus</h2>

'''+h('In a computer\'s window')+table(['Do this','And'],[['Select','Gives the computer the pointer'],['Menu','Takes the pointer back and opens the menu'],['<kbd>Shift</kbd>+<kbd>F11</kbd>','Full screen and back'],['Drop an ISO or floppy image on it','Puts it in the drive'],['Close','Asks whether to hide the window or switch the computer off']])+h('On the icon bar')+table(['Do this','And'],[['Select on the plain QEMU icon (there when no computer is on)','Opens Choices'],['Select on a computer\'s icon','Shows its window'],['Menu on either','Opens its menu']])+h('Menus')+table(['Menu','Items'],[['QEMU\'s icon','Info, Help..., User guide, Start, Choices..., Quit'],['A computer\'s icon','Info, Help..., User guide, Choices..., Quit'],['A computer\'s window','Full screen, Size, CD, Floppy, Send Ctrl-Alt-Delete, Pause, Press power button, Reset..., Switch off...']])+h('In Choices')+table(['Key','Does'],[['<kbd>Return</kbd>','Start'],['<kbd>Escape</kbd>','Cancel']])+'''
<p class="small">QEMU is by Fabrice Bellard and the QEMU team. The RISC OS port, the Choices window, the RISC3D GFX card and its Mac drivers, and the 3dfx card\'s OpenGL drawing are &copy; 2026 Andrew Youll; written with Claude as a coding assistant. Windows, Internet Explorer and Age of Empires are Microsoft\'s, Populous is Electronic Arts\', Mac OS is Apple\'s, Quake III Arena is id Software\'s, and 3dfx and Voodoo were 3dfx Interactive\'s. They\'re shown here running on QEMU, and none is supplied with it.</p>'''

intro=p('QEMU lets your RISC OS computer be a PC or a Power Mac as well. Windows 95, Mac OS 9 and the games and programs of their time run in a window on your desktop, beside everything else.','You don\'t need to know how they work inside. If you can drag a file and follow a set-up program, you can use it.')+h('About this guide')+p('The guide comes with QEMU: choose <b>User guide</b> from the menu on its icon bar icon, and it opens in your web browser. The file is <code>!QEMU.Guide.index/html</code>, if you\'d rather open it yourself.','You don\'t need to read it in order. If you already have a disc image with Windows on it, read %s and then go to %s.'%(C(3),C(5)),'Most of the pictures are of QEMU on a Raspberry Pi 4 and an ARMX6.')+h('This is a beta')+p('This is the fifth public version, beta 5. It has mostly been used with Windows 95, and with Mac OS 9.2.1, on those two machines. Where something hasn\'t been tried, this guide says so.')+h('What we assume you know')+p('The three mouse buttons (<b>Select</b> on the left, <b>Menu</b> in the middle, <b>Adjust</b> on the right), how to drag files, and that you have your own copy of the system you want to run.')+h('The boxes in this guide')+box('tip','A quicker or easier way to do something.')+box('rem','Worth keeping in mind.')+box('warn','Get this wrong and you could lose work.')+box('tech','How it works underneath. You can skip these.')+box('try','A short exercise to do as you read.')

toc='<nav class="toc">\n<h3>Contents</h3>\n<ul>\n<li><a href="#intro">Introduction</a></li>\n'+'\n'.join('<li><a href="#%s">%s</a>\n<ul>%s</ul></li>'%(i,t,''.join('<li><a href="#ch%d">%d. %s</a></li>'%(k,k,ct) for k,ct,_ in cs)) for i,t,s,cs in parts)+'\n<li><a href="#appA">Appendix: keys, mouse and menus</a></li>\n</ul>\n</nav>'
body='\n\n'.join('<h2 class="part" id="%s">%s<small>%s</small></h2>\n\n'%(i,t,s)+'\n\n'.join('<h3 class="chapter" id="ch%d"><span>%d</span> %s</h3>\n\n%s'%(k,k,ct,b) for k,ct,b in cs) for i,t,s,cs in parts)
html='''<!DOCTYPE html>
<html lang="en-GB">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>QEMU User Guide</title>
%s
</head>
<body>
<header class="cover">
<div>
<h1>QEMU User Guide</h1>
<p>A PC or a Power Mac in a window on RISC OS</p>
<p>Start here if you've never used an emulator. If you have, the Technical Stuff boxes and Chapter 18 are for you.</p>
<span class="badge">QEMU 10.2.0 beta 5</span>
</div>
</header>
<main>

%s

<h2 class="part" id="intro">Introduction</h2>

%s

%s

%s
</main>
</body>
</html>
'''%(css,toc,intro,body,appendix)
open('docs/guide/index.html','w').write(html)
ids=set(re.findall(r'id="([^"]+)"',html)); print('bad links',[x for x in re.findall(r'href="#([^"]+)"',html) if x not in ids]); print(len(html), [ (k,ct) for _,_,_,cs in parts for k,ct,_ in cs])
import os
im=set(re.findall(r'images/([a-z0-9-]+\.png)',html)); print('missing',im-set(os.listdir('docs/guide/images')),'unused',set(os.listdir('docs/guide/images'))-im)
