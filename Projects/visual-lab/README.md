# VisualLab

VisualLab is an interactive visualization studio for algorithms, mathematics and scientific research. Its core principle: **the representation follows the subject**. A sorting trace, mathematical object, research dataset and molecular structure need different renderers and different validation.

## Current implementation

- Responsive single-page frontend; no client framework or build step.
- Executable bubble, selection and insertion sort traces with measured comparison/write counts.
- Ulam spiral with prime highlighting, Archimedean spiral and a function plot.
- AI planning API at `POST /api/visualize`, using Vercel AI Gateway's OpenAI-compatible Chat Completions endpoint and server-side structured-response validation.
- Research intake uses only the supplied reference and excerpt; the planner must state missing evidence and limitations.
- No model-generated JavaScript or HTML is executed.

## Run locally

Install the Vercel CLI and run `vercel dev` from this folder. Configure `AI_GATEWAY_API_KEY` and `AI_GATEWAY_MODEL` in Vercel project environment variables or an untracked local `.env.local`. Choose an exact model ID currently available in AI Gateway. Never commit credentials. The deterministic visualizers work without AI configuration.

## Deploy

Import `saiesha/2026` into Vercel and set the project Root Directory to `Projects/visual-lab`. Add `AI_GATEWAY_API_KEY` and `AI_GATEWAY_MODEL` as encrypted environment variables for Preview and Production, then deploy.

## Important boundaries

This is a working foundation, not yet an all-domain scientific renderer. The AI creates a typed visualization plan; only sorting and mathematical renderers are implemented. Protein rendering requires actual PDB/mmCIF coordinates and a molecular renderer. Research figure reconstruction requires paper retrieval/OCR and provenance. Unsolved conjectures must remain explicitly unproved unless an accepted proof is supplied and independently checked. See [AI_DESIGN.md](./AI_DESIGN.md) for architecture and roadmap.

## Next engineering milestones

1. N-Queens/backtracking and graph algorithm renderers.
2. Typed visualization-spec schema with per-renderer validators and test fixtures.
3. Trusted data connectors for papers, datasets and PDB/mmCIF.
4. 3D molecular renderer and numerical simulation engines.
5. Retrieval/citation layer, user sessions, quotas and observability.
