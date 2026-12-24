# 获取官方最新代码
git fetch upstream

# 切换到官方同步分支
git switch official-sync

# 快进同步官方 main
git merge --ff-only upstream/main

# 推送到自己的仓库
git push origin official-sync

# 切换回自己的开发分支
git switch ruoshui-dev

# 合并官方更新
git merge --no-ff official-sync

# 解决 idf.py build 过程中路径过长的问题 
$env:CMAKE_NINJA_FORCE_RESPONSE_FILE = "1"


cd E:\Document\Software\Program\C\ruoshui-robot

$env:CMAKE_NINJA_FORCE_RESPONSE_FILE = "1"

python scripts/build.py ruoshui-robot/s3-wifi --name ruoshui-s3-wifi --language zh-CN --wake-word nihaoxiaozhi

idf.py -p COM10 flash monitor 

python scripts/build.py ruoshui-robot/s3-wifi-motor --name ruoshui-s3-wifi-motor --language zh-TW --wake-word nihaoxiaozhi