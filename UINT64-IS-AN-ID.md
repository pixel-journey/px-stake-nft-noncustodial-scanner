# The top of uint64 is an asset id, not "too big"

`MAX_ASSET_ID` is `18446744073709551615`, which is `2^64 - 1`. A stake row can use that id. The next integer, `2^64`, is refused.

A chain snapshot of asset id `1` does not claim that row, even when the owner name is still `alice`. Same name, different id, is a mismatch. The id `1` is a different asset.

This file does not transfer an NFT.
