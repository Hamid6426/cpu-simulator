## VCPKG Package Manager

```
vcpkg --version
```

If unavailable

```
git clone https://github.com/microsoft/vcpkg.git
cd vcpkg
.\bootstrap-vcpkg.bat
```

Will install at C://Users/<User>
Here <User> = Sarma

If it doesn't start due to unknown terminal like bash or powershell, launch again:
C://Users/<User>/vcpkg/bootstrap-vcpkg.bat

- Verify again

```
vcpkg --version
```

- Temp

```
$env:Path += ";C:\Users\Sarma\vcpkg"
vcpkg --version
```

- Maybe PATH issue, so add the path in advance settings > environment variables > Path > Add C:\Users\Sarma\vcpkg
- Verify differently, if PATH is getting annoying using powershell or cmd after restarting terminals

```
C:\Users\Sarma\vcpkg\vcpkg.exe --version
```
