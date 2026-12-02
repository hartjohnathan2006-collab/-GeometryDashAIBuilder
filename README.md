# AI Builder V1 &#40;source prototype&#41;

Target: Geode 5\.11\.2, GD 2\.2081, iOS\. Adjust mod\.json and API code for other versions\. Not compiled or tested in game\.
Create an empty GitHub repository, upload the contents of this folder including \.github/workflows/build\.yml, then open Actions and run Build iOS mod\. Download the artifact ZIP and extract the \.geode package if the build succeeds\. Use Geode’s local mod installation mechanism\. Back up your levels first\.
Prompt examples: 30 seconds harder 120 BPM platforms orbs; 20 seconds easy 100 BPM ship; 15 seconds harder pads decorations\.
The editor button opens a simple inline panel\. The generator appends editable objects to the right of existing objects\. Undo AI selects the latest generated batch for manual deletion\. No actual LLM, no guaranteed beat synchronization or playability\. The build is the first native API compatibility test\.
