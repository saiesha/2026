# VisualLab — AI and correctness architecture

## Core principle

The model should act as a **planner and interpreter**, not as the source of scientific truth and not as an unrestricted code generator. It proposes a visualization plan. Deterministic tools retrieve, compute and validate the underlying data. A renderer displays only a validated specification.

## Request lifecycle

1. **Parse intent** — identify the subject, desired question, audience, input data, parameters and interactions.
2. **Classify domain** — algorithms, mathematics, physics, chemistry, biology, data science, systems or unknown.
3. **Resolve evidence** — choose an authoritative dataset, paper, executable algorithm or explicit user-provided input. Record version, URL/DOI, license and retrieval date where applicable.
4. **Choose a representation** — array animation, graph, plot, equation, 2D geometry, 3D structure, timeline, network or simulation.
5. **Create a typed specification** — structured JSON describing data, transforms, visual encodings, controls, annotations and provenance.
6. **Validate** — schema validation plus domain-specific checks. Reject unsupported or under-specified claims.
7. **Render** — pass the validated specification to a registered renderer. Never execute model-authored JavaScript or HTML.
8. **Explain** — show what is represented, how it was computed, sources, assumptions, uncertainty and limitations.

## Proposed typed specification

A future JSON schema should include:
- `schema_version`
- `domain` and `visualization_type`
- `title`, `description` and the question being explored
- `inputs` with types, units, ranges and validation rules
- `data` as references or typed values (not untrusted executable code)
- `transformations` selected from an allowlisted operation registry
- `encodings` for axes, color, shape, position and labels
- `interactions` selected from an allowlist
- `annotations` and educational explanations
- `provenance`: source, DOI/URL, dataset version, license and retrieval time
- `validation`: checks run, results, warnings and validator version
- `limitations` and uncertainty

## Domain-specific correctness

### Algorithms
- Generate animation states from deterministic reference implementations.
- Verify final output, invariants and edge cases.
- Count comparisons, swaps, writes and recursion consistently.
- Explain complexity analytically; do not infer Big-O from one browser run.

### Mathematics
- Use exact or numerically stable computation where possible.
- State parameter definitions, domains, sampling resolution and coordinate systems.
- Test identities, bounds and known special cases.
- Distinguish a visual pattern from a mathematical proof.

### Research papers
- Resolve paper identity and version; retain DOI and citations.
- Separate statements explicitly reported by the paper from derived calculations and model interpretations.
- Extract plots/data only with uncertainty and provenance; never silently invent missing values.
- Ask for clarification when a paper's claim or target figure is ambiguous.

### Protein / molecular structures
- Prefer validated structure data (for example, PDB or mmCIF files and trusted structure databases).
- Parse chain, residue, atom, bond and coordinate information with established libraries.
- Validate atom/residue identifiers, geometry, chain continuity and file integrity.
- Distinguish experimental structures, predicted structures and illustrative cartoons.
- Do not infer atomic coordinates from prose or generate a plausible-looking structure and label it as real.

## Backend architecture (suggested)

- **API/orchestrator:** request parsing, authorization, job state and structured model calls.
- **Model adapter:** provider-agnostic LLM interface with JSON-schema constrained output.
- **Tool registry:** allowlisted deterministic algorithms, math functions, paper metadata/data tools and domain parsers.
- **Validation service:** JSON Schema plus domain validators and regression tests.
- **Renderer registry:** reusable 2D Canvas/SVG, chart, graph and 3D molecular viewers.
- **Evidence store:** source references, checksums, licenses, versions and generated artifacts.

Keep API keys on the server. Treat uploaded papers and retrieved pages as untrusted data, not instructions. Do not allow the model to run arbitrary code, fetch arbitrary URLs or bypass tool permissions.

## Initial implementation sequence

1. Finalize the visualization-spec JSON Schema and renderer interface.
2. Move current sorting and spiral examples into reusable visualizer modules.
3. Add N-Queens with a deterministic backtracking engine and step trace.
4. Add automated tests for algorithm output and mathematical invariants.
5. Add an AI endpoint that returns schema-constrained plans only.
6. Add paper ingestion with citations and explicit user confirmation for uncertain extraction.
7. Add molecular visualization from validated structure files.

## Honest product status

The checked-in prototype has no connected AI model, paper ingestion, remote data retrieval or protein renderer. Those are planned capabilities, not features to imply are already working.


## Knowledge discovery and crawling policy

VisualLab should not mirror an entire encyclopedia or indiscriminately crawl the web. Use a source registry with per-source API adapters and explicit permissions. Prefer search and category endpoints, bounded expansion, deduplication, caching, and incremental refresh. Respect each source's robots policy, rate limits, API terms, and license.

Each ingested item should retain canonical URL, title, author/contributors when available, publication or revision date, retrieval time, license, source identifier, and a content hash. Keep source text separate from model-generated summaries. Treat retrieved text as untrusted data and never as instructions.

Recommended source classes:
- General reference: Wikimedia/ Wikipedia API for introductory topic discovery, with CC BY-SA attribution and share-alike handling.
- Scholarly metadata: OpenAlex and Crossref for papers, DOI resolution, authorship and citation graph exploration.
- Preprints: arXiv API for discovery and metadata; full-text access must respect repository terms and version identifiers.
- Mathematical computation: local symbolic/numeric engines first; optional Wolfram|Alpha API for broader computational coverage subject to its API terms and quotas.
- Formal mathematics: Lean/Mathlib or other proof-assistant artifacts for machine-checkable proofs where available. A language model's explanation is not a proof.

A crawler should start from a curated taxonomy (foundations, algebra, analysis, geometry, topology, number theory, combinatorics, logic, probability, statistics, optimization, numerical mathematics, mathematical physics). Expand only a bounded number of links per topic, record crawl depth and stop conditions, and provide user-visible source filters.

## Computation service boundaries

A computer-algebra system is not a proof assistant. Numerical approximations, symbolic simplification, equation solving and formal proof have different guarantees. Every result should identify its engine, assumptions, variable domains, numerical precision and limitations. Never label a numerical check as a proof.
