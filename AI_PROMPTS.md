# AI handoff — non-custodial NFT stake scanner

## Agent tooling

```bash
git clone https://github.com/wharfkit/skill.git ~/.claude/skills/wharfkit
# https://github.com/atomicassets/atomic-knowledge — pin commit, AGENTS.md
```

| Source | Role |
| --- | --- |
| [atomicassets-contract](https://github.com/pinknetworkx/atomicassets-contract) | Asset owner row |
| [masterchef](https://github.com/pixel-journey/px-stake-nft-custodial-masterchef) | Custodial opposite |
| [invariant-kit](https://github.com/pixel-journey/px-invariant-kit) | Stricter names (no `.`) |

## Non-negotiables

1. **Non-custodial:** player keeps the NFT.
2. Claim requires a **fresh** owner match read **inside** the action.
3. Client-supplied owner is how the gate is lied to. Compare asset id first, then owner.
4. Transfer-away settle pays reward **0** unless a new test says otherwise.
5. `MAX_WEIGHT` (`1_000_000`) is a teaching cap, not a chain limit.
6. This lab allows `.` in names; invariant-kit `name.ts` does not — do not merge without a test.
7. This is **not** emission math (that is masterchef).
8. Owner re-read pattern ports; table layouts and AA account are chain-local.

## Prompt seeds

- "Claim after transfer-away — what reward and what row state?"
- "Show why client-supplied owner must not satisfy the gate."
- "Contrast with custodial chef that holds the NFT."
- "Refuse merging name rules with invariant-kit without a test."

## Do not

- Trust client owner without a chain row.
- Claim this lab moves the NFT into the contract.
- Copy masterchef debt index into this product without tests.
