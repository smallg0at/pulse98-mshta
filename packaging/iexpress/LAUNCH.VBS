Set fso=CreateObject("Scripting.FileSystemObject")
Set sh = CreateObject("Wscript.Shell")
dir = fso.GetParentFolderName(Wscript.ScriptFullName)
sh.Run "mshta.exe """ & dir & "\PULSE98.hTA""", 1, True