# Non-custodial NFT stake scanner

Educational ownership gate: register a stake pointer without moving the NFT; claim only when chain snapshot owner still matches; settle stale rows with **reward 0**. Pure TypeScript — no AtomicAssets RPC.

| Doc | Role |
| --- | --- |
| [EDUCATION.md](EDUCATION.md) | Why stored owner is not enough |
| [WORKED-EXAMPLES.md](WORKED-EXAMPLES.md) | Claim vs settle tables |
| [TIPS.md](TIPS.md) | Snapshot in the same action |
| [SECURITY.md](SECURITY.md) | Stale-snapshot attack |
| [SOURCES.md](SOURCES.md) | AtomicAssets owner truth |

Emission math: [custodial masterchef](https://github.com/pixel-journey/px-stake-nft-custodial-masterchef).

Asset id `18446744073709551615` registers. A snapshot of asset id `1` with the same owner name is a different asset. [UINT64-IS-AN-ID.md](UINT64-IS-AN-ID.md).

```bash
npm test
```

MIT — Pixel Journey


## C++ Smart Contract (`contracts/src/px_noncustodial_stake.cpp`)

This repository now includes a compiling Antelope / WAX C++17 contract (`px_noncustodial_stake`) built deterministically in CI via `waxteam/cdt:v5.0.3wax02-v4.1.0`.

- **Status**: Educational example — not deployed on WAX mainnet and not audited.

### Non-Custodial Trade-Offs & RAM Costs

- **Mid-stake transfers**: Because the NFT never leaves the user's wallet, the owner can transfer, list, or burn it at any moment without notifying this contract. Therefore, `claim(asset_id)` **must re-verify live ownership** directly against `atomicassets::assets` (scoped by `owner`) on every claim.
- **Stale rows & permissionless `settle`**: If an NFT is sold mid-stake, `claim` refuses and anyone (such as the new buyer) can call `settle(asset_id)` to clear the stale pointer with **0 reward** so the new owner can register it.
- **Flash-transfer caveat**: Pure point-in-time ownership checks cannot distinguish someone who held continuously from someone who transferred away and bought back before `claim`. If continuous holding is economically critical, use custodial staking or snapshot-based off-chain verification.
- **RAM costs**: The registering `owner` pays RAM (~200–260 bytes for the `stakes` row + `byowner` secondary index), and that RAM is refunded automatically when `unstake` or `settle` erases the row.

### Read More

- [WAX AtomicAssets Tutorial](https://docs.wax.io/build/tutorials/howto_atomicassets)
- [Antelope Multi-Index Tables](https://docs.antelope.io/)
