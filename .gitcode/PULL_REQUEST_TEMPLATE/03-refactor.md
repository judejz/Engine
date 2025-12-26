---
title: "[refactor][engine] #<issue> <简明标题（≤50字符）>"
---

📌 提交规范 → [CJMP PR 提交规范](https://gitcode.com/CJMP/Docs/blob/main/zh-cn/contribute/doc-template/MergeRequest-template.md)

> 提示：
> - 创建 PR 后，请在右侧手动 **关联 Issue**
> - 如需添加里程碑，请在右侧选择 **Milestone**
> - PR 更新后，如需触发门禁：评论 **retest**
> - 合入要求：至少 **1 名评审人 +1** 且至少 **1 名测试人员 +1**

# 重构 PR 模板

## 关联信息
- Issue：#<issue>
- 里程碑（可选）：<milestone>
- 重构范围：<modules/paths>

## 重构背景（必填）
**现状问题：**
- （重复/复杂/易错点是什么）

**优化目标：**
- （例如：复用率提升、复杂度降低、风险减少）

## 详细描述（必填）
**重构策略：**
1.
2.
3.

**风险控制：**
- 保持原有行为不变的策略：

## 用户可见变更（若无则写“无”）
- 无

## 自验方案（必填）
✅ 测试用例：
- （单测/集成/回归用例）

🔧 验证环境：
- 版本/分支/commit：
- 设备与系统：