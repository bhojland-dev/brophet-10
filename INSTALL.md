# Install Brophet-10 on your Mac

Download Brophet-10 from https://github.com/bhojland-dev/brophet-10-download (the **Download Brophet-10 for Mac** button).

1. Double-click the downloaded **Brophet-10-Installer.pkg**. (If you downloaded a zip file instead, double-click it first to unzip it.)
2. The first time, macOS says it cannot verify that the file is free of malware, because Brophet-10
   is not signed by Apple. Click **Done** (not "Move to Bin"), and then:
   - Open **System Settings → Privacy & Security**
   - Scroll down to the message about "Brophet-10-Installer.pkg" and click **Open Anyway**
   - Enter your password
3. Follow the installer: **Continue → Install**. Under *Customize* you can leave out the AU, the VST3 or the app.
4. Restart your music app and find **Brophet-10** among your instruments.

The installer puts the files here:

| Part | For | Location |
|---|---|---|
| Audio Unit | GarageBand, Logic Pro, MainStage | `/Library/Audio/Plug-Ins/Components/Brophet-10.component` |
| VST3 | Ableton Live, Bitwig, Cubase, Reaper and others | `/Library/Audio/Plug-Ins/VST3/Brophet-10.vst3` |
| App | Play without a music app | `/Applications/Brophet-10.app` |

**Updating?** Install the new version the same way. Quit your music app completely first (**⌘Q**) and open it again afterwards, so it loads the new version.

**Logic Pro doesn't find it?** Open *Logic Pro → Settings → Plug-in Manager* and click *Reset & Rescan Selection*.

**Uninstall:** delete the three files above.
