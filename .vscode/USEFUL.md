# What else can we set up here?

.vscode directory is ignored by git, but forecely added a couple of files which are commony used. (Example: launch.json, tasks.json, c_cpp_properties.json)

Other files can be used to modify the development envinronment.

## <directory>.cmake file

User can create a `<directory>.cmake` file, which will be loade automatically by cmake in time of genration if the directory name in the build directory has the same name.

For example.

Debug.cmake:

```
set(ARRAKIS_UseLLVMLinker ON CACHE BOOL "" FORCE)
#set(ARRAKIS_DebugCMake ON CACHE BOOL "" FORCE)
```

## settings.json

This is a client only file.

Useful values:

```
{
  "search.exclude": {
     "Arrakis/build": true,
     "Arrakis/ThirdParty": true
   }
}
```

And for Catch2 tehsting:

```
{
  "catch2TestExplorer.executables": [
   {
     "name": "${dirname} : ${name}",
     "path": "./Arrakis/build/Debug",
     "regex": "(t|T)est([A-z0-9]*).exe",
     "regexRecursive": false,
     "workerMaxNumber": 1,
     "cwd": "${absDirname}"
   }
  ],
  "catch2TestExplorer.debugConfigurationTemplate": {
    "type": "cppvsdbg",
    "program": "${exec}",
    "args": "${args}",
    "cwd": "${cwd}",
    "env": "${envObj}",
    "stopAtEntry": false,
    "externalConsole": true
  }
}
```

For keybindings:
File->Preferences->KeyBoard shortcuts->"For advanced customizations open and edit keybindings.json"

Example:
```
[
  {
    "key": "f7",
    "command": "workbench.action.tasks.runTask",
    "args": "(Debug) ninja"
  }
]
```
