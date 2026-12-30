import { describe, it } from "node:test";
import assert from "node:assert/strict";
import { MAX_ASSET_ID, assertClaimable, registerStake } from "./scanner.ts";

describe("the top of uint64 is an asset id", () => {
  it("registers 2^64-1 and refuses a snapshot of a different id", () => {
    assert.equal(MAX_ASSET_ID, 18446744073709551615n);
    const row = registerStake(MAX_ASSET_ID, "alice", 1n);
    assert.equal(
      assertClaimable(row, { assetId: MAX_ASSET_ID, owner: "alice" }),
      1n,
    );
    assert.throws(
      () => assertClaimable(row, { assetId: 1n, owner: "alice" }),
      /mismatch/,
    );
  });
});
