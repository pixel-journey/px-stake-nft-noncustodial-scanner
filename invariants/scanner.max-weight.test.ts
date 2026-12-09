import { describe, it } from "node:test";
import assert from "node:assert/strict";
import {
  isClaimRoute,
  isMaxWeight,
  MAX_WEIGHT,
  registerStake,
} from "./scanner.ts";

describe("isMaxWeight", () => {
  it("is true only at MAX_WEIGHT", () => {
    const row = registerStake(1n, "alice", MAX_WEIGHT);
    assert.equal(isMaxWeight(row), true);
    assert.equal(
      isClaimRoute(row, { assetId: 1n, owner: "alice" }),
      true
    );
    const small = registerStake(2n, "alice", 1n);
    assert.equal(isMaxWeight(small), false);
  });
});
