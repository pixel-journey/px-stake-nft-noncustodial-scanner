import { describe, it } from "node:test";
import assert from "node:assert/strict";
import {
  isClaimRoute,
  isSettleRoute,
  isStale,
  registerStake,
} from "./scanner.ts";

describe("isSettleRoute", () => {
  it("is true when the NFT moved", () => {
    const row = registerStake(1n, "alice", 10n);
    const chain = { assetId: 1n, owner: "bob" };
    assert.equal(isStale(row, chain), true);
    assert.equal(isSettleRoute(row, chain), true);
    assert.equal(isClaimRoute(row, chain), false);
  });
});
