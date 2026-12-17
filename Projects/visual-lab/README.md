# VisualLab

**From ideas to visualizations.** An experimental, AI-assisted workspace for exploring algorithms, mathematics and scientific research.

## Run locally
Open `index.html` in a modern browser. The current prototype is dependency-free and runs entirely on the client.

## Current prototype
- Sorting laboratory: bubble, selection and insertion sort, with animated operations and adjustable array size/speed.
- Mathematical playground: Ulam spiral with prime highlighting and an Archimedean spiral with adjustable sampling range.
- Research workspace: paper-to-visualization brief and examples of scientific visualization categories.
- AI Studio: turns a natural-language request into a draft visualization brief/specification. It does **not** call an AI model yet.

## Product direction
VisualLab should support three layers:
1. **Deterministic visualizers** for known algorithms and mathematical models.
2. **Domain adapters** for scientific data (for example, PDB/mmCIF protein structures, simulation outputs and research datasets).
3. **AI orchestration** that interprets requests and produces a typed, validated visualization specification—not arbitrary executable code.

Read [AI_DESIGN.md](./AI_DESIGN.md) before implementing model integration.

## Accuracy principles
- Never treat a plausible-looking picture as evidence of correctness.
- Preserve units, coordinate systems, assumptions and data provenance.
- Validate algorithms against known invariants and scientific models against domain-specific validators.
- Show source, uncertainty and limitations beside generated results.
- Do not fabricate missing experimental data or molecular coordinates.

## Roadmap
- [x] Initial interactive sorting visualizer
- [x] Ulam and Archimedean spiral generators
- [x] Research visualization workflow concept
- [x] AI specification prototype
- [ ] Backtracking visualizer (N-Queens / maze)
- [ ] Graph and pathfinding visualizers
- [ ] Reusable visualization-spec schema and renderer registry
- [ ] AI backend with structured output and tool routing
- [ ] Paper ingestion, citation/provenance tracking and figure/data extraction
- [ ] Scientific adapters, starting with molecular structures
- [ ] Automated correctness and regression test suite

## Status
Early prototype / active development. No AI provider, paper retrieval service or scientific data backend is connected yet.
