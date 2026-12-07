import { describe, it } from "node:test";
import assert from "node:assert/strict";
import {
  isClaimRoute,
  isStale,
  registerStake,
  stakeRoute,
} from "./scanner.ts";

describe("isClaimRoute", () => {
  it("is true while the owner matches and false after a move", () => {
    const row = registerStake(1n, "alice", 10n);
    const same = { assetId: 1n, owner: "alice" };
    assert.equal(stakeRoute(row, same), "claim");
    assert.equal(isClaimRoute(row, same), true);
    assert.equal(isStale(row, same), false);
    const moved = { assetId: 1n, owner: "bob" };
    assert.equal(isClaimRoute(row, moved), false);
    assert.equal(isStale(row, moved), true);
  });
});
