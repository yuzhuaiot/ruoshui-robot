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