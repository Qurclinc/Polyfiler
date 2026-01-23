$(document).ready(() => {
    $('input[type="file"]').each(function() {
        const $input = $(this);
        const filetype = $input.attr('id').replace('file-', '');
        const $status = $('#status-' + filetype);
        
        $input.on('change', function() {
            const file = $input[0].files[0];

            if (file) {
                var formData = new FormData();
                formData.append("file", file)
                $.ajax({
                    type: "POST",
                    contentType: false,
                    processData: false,
                    url: `/add/${filetype}`,
                    data: formData,
                    dataType: "json",
                    success: function (response) {
                        if (response.error === ""){
                            console.log("FAIL")
                        } else {
                            console.log("SUCCESS");
                        }
                    }
                });
                $status.text(`Selected: ${file.name}`);

            } else {
                $status.text('Not set');
            }

            checkMergeButton();
            
        });
    });
});

function checkMergeButton() {
    let filesCount = 0;
    $('input[type="file"]').each(function() {
        if (this.files && this.files.length > 0) {
            filesCount++;
        }
    }).length;
    
    $("#merge-btn").prop("disabled", filesCount < 2);
}

function removeFile(filetype) {
    $.ajax({
        type: "POST",
        url: `/remove/${filetype}`,
        success: function (response) {
            console.log(response.details);
        }
    });

    $("#file-" + filetype).val("")
    $('#status-' + filetype).text("Not set")

    checkMergeButton()
}

function showLoader() {
    const $loader = $('#loader-overlay');
    const $loaderText = $('.loader-text');
    const $loaderDetails = $('#loader-details');
    $loaderText.text("Merging your polyfile...");
    $loaderDetails.text('');
    
    $loader.addClass('active');
}

function hideLoader() {
    const $loader = $('#loader-overlay');
    $loader.removeClass('active');
    
    if (window.loaderInterval) {
        clearInterval(window.loaderInterval);
        window.loaderInterval = null;
    }
}

function merge() {
    //Loader
    showLoader()

    // Generate
    $.ajax({
        type: "GET",
        url: "/merge",
        xhrFields: { 
            responseType: 'blob'
        },
        dataType: "binary",
        success: function (blob) {
            const url = URL.createObjectURL(blob);
            const dummy = document.createElement("a");
            dummy.style.display = "none";
            dummy.href = url;

            const timestamp = Date.now();
            const filename = `polyfile${timestamp}.void`;

            dummy.download = filename;

            document.body.appendChild(dummy);
            dummy.click();
            document.body.removeChild(dummy);

            setTimeout(() => URL.revokeObjectURL(url), 100);

            $.ajax({
                type: "GET",
                url: "/cleanup"
            });
            hideLoader()
        },
        fail: function (response) {
            console.log("FAILED")
            hideLoader()
        }
    });

    // Cleanup
    $("input[type='file']").each(function() {
        const $input = $(this);
        const filetype = $input.attr('id').replace('file-', '');
        $("#file-" + filetype).val("")
        $('#status-' + filetype).text("Not set")

        checkMergeButton()
    })
}