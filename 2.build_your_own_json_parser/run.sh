echo "Running tests..."
echo ""
echo "Step 1"
echo ""
./out/jsonp ./tests/step1/invalid.json
echo $?
./out/jsonp ./tests/step1/valid.json
echo $?
echo ""
echo "Step 2"
echo ""
./out/jsonp ./tests/step2/invalid.json
echo $?
./out/jsonp ./tests/step2/invalid2.json
echo $?
./out/jsonp ./tests/step2/valid.json
echo $?
./out/jsonp ./tests/step2/valid2.json
echo $?
echo ""
echo "Step 3"
echo ""
./out/jsonp ./tests/step3/invalid.json
echo $?
./out/jsonp ./tests/step3/valid.json
echo $?
echo ""
echo "Step 4"
echo ""
./out/jsonp ./tests/step4/invalid.json
echo $?
./out/jsonp ./tests/step4/valid.json
echo $?
./out/jsonp ./tests/step4/valid2.json
echo $?
