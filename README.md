# CHROME TOOLS EDITOR

The toolset for Supernatural: Chrome Lamented and Lonely Space Game.
Currently a flaming piece of hot garbage, working on fixes. Currently
powered by a modified GemRB, Qt6, and cl-tools.

## WHAT THE FUCK DO I  DO
```bash
# launch the editor normal style
./chrome-tools

# launch the editor with a specific file type in mind

./chrome-tools --project /whatever

# switch active project

./cl-tool project activate /whatever
./run_dev.sh
```

## HOW THE FUCK DO I DEV

``` bash
# for Chrome Tools edits
cmake --build tools/chrome_tools_qt/build -j$(nproc)

# for GemRB edits
cmake --build engine/build -j$(nproc)

# for verification
./chrome-tools --verify
./run_dev.sh --verify

# for repo updates

git add .
git commit -m "Some bullshit got broke"
git push origin main

```

`

Run at your own risk. Make blow your computer into fucking smitherines. Don't say
i DIndt warn you.
