# VisualLab

VisualLab is an interactive knowledge, computation and visualization studio. Its central idea is that the representation follows the subject: algorithm traces, symbolic mathematics, article knowledge, research evidence and molecular structures each need different data and validation.

## Implemented

### Algorithm visualizer
- Bubble, selection, insertion, quick, merge and heap sort.
- Step-by-step traces with comparisons, writes/swaps and complexity notes.
- Adjustable input size and animation speed.

### Mathematical playground
- Ulam spiral with prime highlighting.
- Archimedean spiral.
- Function plot.

### Symbolic math engine
- Evaluate, simplify, factor, expand, differentiate, integrate and solve.
- Powered by the Nerdamer browser bundle; expressions are processed locally in the browser. No model-generated code is executed.
- Optional Wolfram|Alpha API mode via a server-side `WOLFRAM_APP_ID` environment variable.

### Knowledge explorer
- On-demand Wikipedia search and article previews.
- Related article links for exploratory browsing.
- Source links, related-concept exploration and licensing/attribution guidance.\n\n### Scholarly discovery\n- Crossref bibliographic metadata search for papers and DOI links.\n- Paper records can be handed into the existing research workspace for AI-assisted planning.\n- Metadata search does not imply full-text access or validate the paper.
- Uses Wikimedia's public MediaWiki API; this is a bounded, user-initiated explorer, not a bulk crawler or a mirror of Wikipedia.

### AI visualization planner
- Typed visualization plans through Vercel AI Gateway.
- The model selects a representation and states data requirements, validation and limitations.
- The planner must not fabricate proof, experimental values, molecular coordinates or citations.

## Local development

Install the Vercel CLI and run `vercel dev` from this directory. Set `AI_GATEWAY_MODEL` and configure Vercel OIDC or an `AI_GATEWAY_API_KEY` for AI planning. Optional integrations:
- `WOLFRAM_APP_ID` — enables Wolfram|Alpha API queries. Wolfram offers limited free non-commercial API access; review its current terms and pricing before production use.
- Never commit secrets. Use Vercel environment settings or an untracked `.env.local`.

The deterministic algorithm, symbolic math and Wikipedia features do not require an AI model. The symbolic engine works without a Wolfram key.

## Deploy on Vercel

The Vercel project root is `Projects/visual-lab`. Pushes to `main` trigger deployments. Functions run in the configured Mumbai region.

## Data and licensing principles

- Wikipedia content is generally available under CC BY-SA, with attribution and share-alike obligations; individual media may have separate licenses. Preserve article links and attribution.
- Respect Wikimedia's API identification, rate-limit and robot policies. Do not recursively scrape the entire site or bypass limits.
- Prefer primary literature, official datasets and domain-specific repositories when a mathematical or scientific claim needs verification.
- Keep source, version, license, retrieval date and transformation provenance with imported data.

## Current boundaries

This is an expanding foundation, not yet a complete Wolfram Alpha replacement or universal scientific renderer. The knowledge explorer searches Wikipedia on demand and follows article links; it does not ingest all mathematics literature. Symbolic math coverage is bounded by Nerdamer and optional Wolfram API access. The Nerdamer bundle is loaded from jsDelivr, so the symbolic engine requires an internet connection on first load. Protein rendering, paper full-text retrieval, OCR/figure extraction, graph/backtracking visualizers, numerical ODE/PDE solvers and proof checking remain future modules.

## Roadmap

1. Add algorithm families: searching, graph traversal, shortest paths, dynamic programming, recursion and backtracking.
2. Add math modules: linear algebra, number theory, probability/statistics, discrete math, geometry, calculus, differential equations and numerical methods.
3. Build a curated topic graph and persistent search index from licensed/open sources.
4. Add primary-source discovery (OpenAlex, Crossref, arXiv) and structured citation metadata.
5. Add proof-assistant integration and explicit conjecture/proof status.
6. Add PDB/mmCIF parsing and a validated 3D molecular renderer.
7. Add richer numerical computation and domain-specific scientific simulation.
